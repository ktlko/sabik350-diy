// iaq_core_emu.h – emulacia ams/ScioSense iAQ-Core P (I2C slave 0x5A) na ESP32-C3.
// ESPHome, framework arduino aj esp-idf, ESP32 aj ESP32-C3 (piny SDA/SCL musia byt < 32). Patri do /config/esphome/ vedla voc-emu.yaml.
// Doska rekuperacie je master a cita 9 bajtov (podla datasheetu iAQ-Core):
//   [0..1] prediction  CO2-ekvivalent [ppm], 450..2000, big-endian
//   [2]    status      0x00 OK, 0x10 RUNIN (zahrievanie), 0x01 BUSY, 0x80 ERROR
//   [3..6] resistance  odpor senzora [Ohm], big-endian
//   [7..8] TVOC        [ppb], 125..600, big-endian
// Bez CRC. Zapisy (ak nejake pridu) sa potvrdia ACK a zalogujuju, inak ignoruju.
// NEOVERENE na skutocnej doske – pocet citanych bajtov a frekvenciu ukaze log.
#pragma once
#include <cstdint>
#include <cstdio>
#include <string>
#include "esp_attr.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "soc/gpio_reg.h"
#include "esp_intr_alloc.h"

namespace iaqemu {

static const char *const TAG = "iaq_emu";
static const uint8_t ADDR = 0x5A;

static uint8_t g_buf[2][9];
static volatile uint8_t g_idx = 0;
static volatile uint32_t g_reads = 0, g_writes = 0, g_isr = 0;
static volatile uint8_t g_last_len = 0;     // kolko bajtov si doska naposledy precitala
static volatile uint8_t g_last_w[4];
static volatile uint8_t g_last_wlen = 0;

// odpoved sa predpocita mimo ISR (dvojity buffer)
inline void set_values(int co2, uint8_t status, uint32_t res, int tvoc) {
  if (co2 < 450) co2 = 450;
  if (co2 > 2000) co2 = 2000;
  if (tvoc < 125) tvoc = 125;
  if (tvoc > 600) tvoc = 600;
  uint8_t n = g_idx ^ 1;
  uint8_t *b = g_buf[n];
  b[0] = co2 >> 8; b[1] = co2 & 0xFF;
  b[2] = status;
  b[3] = res >> 24; b[4] = (res >> 16) & 0xFF; b[5] = (res >> 8) & 0xFF; b[6] = res & 0xFF;
  b[7] = tvoc >> 8; b[8] = tvoc & 0xFF;
  g_idx = n;
}

// ================= Softverovy I2C slave (ako v sdp810_emu.h) =================
enum SwState : uint8_t { S_IDLE, S_ADDR, S_ADDR_ACK, S_WRITE, S_WRITE_ACK, S_READ, S_READ_ACK, S_IGNORE };

struct SwBus {
  bool ok = false;
  int sda = -1, scl = -1;
  uint32_t sda_bit = 0, scl_bit = 0;
  volatile uint8_t st = S_IDLE;
  volatile bool scl_lvl = true, sda_lvl = true;
  volatile uint8_t bit_cnt = 0, cur = 0, rw = 0;
  volatile uint8_t wlen = 0;
  const uint8_t *tx = nullptr;
  volatile uint8_t tx_idx = 0, tx_byte = 0;
  volatile bool did_read = false, did_write = false;
};
static SwBus B;

static inline void IRAM_ATTR sda_low() { REG_WRITE(GPIO_ENABLE_W1TS_REG, B.sda_bit); }
static inline void IRAM_ATTR sda_rel() { REG_WRITE(GPIO_ENABLE_W1TC_REG, B.sda_bit); }
static inline void IRAM_ATTR out_bit() {
  if ((B.tx_byte >> (7 - B.bit_cnt)) & 1) sda_rel(); else sda_low();
  B.bit_cnt++;
}
static inline void IRAM_ATTR load_byte() { B.tx_byte = (B.tx_idx < 9) ? B.tx[B.tx_idx] : 0xFF; }

static void IRAM_ATTR finish() {
  if (B.did_read) { g_reads++; g_last_len = B.tx_idx + 1; B.did_read = false; }
  if (B.did_write) { g_writes++; g_last_wlen = B.wlen; B.did_write = false; }
}

static void IRAM_ATTR isr(void *) {
  uint32_t in = REG_READ(GPIO_IN_REG);
  bool scl = in & B.scl_bit, sda = in & B.sda_bit;
  bool scl_p = B.scl_lvl, sda_p = B.sda_lvl;
  B.scl_lvl = scl; B.sda_lvl = sda;
  g_isr++;

  if (scl && scl_p) {                        // START / STOP
    if (sda == sda_p) return;
    finish();
    sda_rel();
    if (!sda) { B.st = S_ADDR; B.bit_cnt = 0; B.cur = 0; B.wlen = 0; }
    else B.st = S_IDLE;
    return;
  }
  if (scl && !scl_p) {                       // nabezna hrana: vzorkovanie
    if (B.st == S_ADDR || B.st == S_WRITE) {
      if (B.bit_cnt < 8) { B.cur = (B.cur << 1) | (sda ? 1 : 0); B.bit_cnt++; }
    } else if (B.st == S_READ_ACK) {
      B.rw = sda ? 2 : 1;
    }
    return;
  }
  if (!scl && scl_p) {                       // dobezna hrana: slave meni SDA
    switch (B.st) {
      case S_ADDR:
        if (B.bit_cnt == 8) {
          if ((B.cur >> 1) == ADDR) { B.rw = B.cur & 1; sda_low(); B.st = S_ADDR_ACK; }
          else B.st = S_IGNORE;
        }
        break;
      case S_ADDR_ACK:
        sda_rel();
        if (B.rw) {
          B.tx = g_buf[g_idx]; B.tx_idx = 0; B.did_read = true;
          load_byte(); B.bit_cnt = 0; out_bit(); B.st = S_READ;
        } else {
          B.st = S_WRITE; B.bit_cnt = 0; B.cur = 0; B.did_write = true;
        }
        break;
      case S_WRITE:
        if (B.bit_cnt == 8) {
          if (B.wlen < 4) g_last_w[B.wlen] = B.cur;
          B.wlen++;
          sda_low(); B.st = S_WRITE_ACK;
        }
        break;
      case S_WRITE_ACK:
        sda_rel(); B.st = S_WRITE; B.bit_cnt = 0; B.cur = 0;
        break;
      case S_READ:
        if (B.bit_cnt < 8) out_bit();
        else { sda_rel(); B.rw = 0; B.st = S_READ_ACK; }
        break;
      case S_READ_ACK:
        if (B.rw == 1) { B.tx_idx++; load_byte(); B.bit_cnt = 0; out_bit(); B.st = S_READ; }
        else { sda_rel(); B.st = S_IGNORE; }
        break;
      default: break;
    }
  }
}

inline void begin(int sda, int scl) {
  set_values(450, 0x10, 250000, 125);        // do prveho merania: zahrievanie
  B.sda = sda; B.scl = scl;
  B.sda_bit = 1UL << sda; B.scl_bit = 1UL << scl;
  gpio_config_t c = {};
  c.pin_bit_mask = (1ULL << sda) | (1ULL << scl);
  c.mode = GPIO_MODE_INPUT;
  c.pull_up_en = GPIO_PULLUP_DISABLE;
  c.pull_down_en = GPIO_PULLDOWN_DISABLE;
  c.intr_type = GPIO_INTR_ANYEDGE;
  gpio_config(&c);
  REG_WRITE(GPIO_OUT_W1TC_REG, B.sda_bit);
  REG_WRITE(GPIO_ENABLE_W1TC_REG, B.sda_bit | B.scl_bit);
  uint32_t in = REG_READ(GPIO_IN_REG);
  B.scl_lvl = in & B.scl_bit; B.sda_lvl = in & B.sda_bit;
  esp_err_t e = gpio_install_isr_service(ESP_INTR_FLAG_IRAM | ESP_INTR_FLAG_LEVEL3);
  if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) gpio_install_isr_service(ESP_INTR_FLAG_IRAM);
  B.ok = gpio_isr_handler_add((gpio_num_t) sda, isr, nullptr) == ESP_OK &&
         gpio_isr_handler_add((gpio_num_t) scl, isr, nullptr) == ESP_OK;
  ESP_LOGI(TAG, "softverovy slave 0x5A (SDA=%d, SCL=%d) %s", sda, scl, B.ok ? "OK" : "CHYBA");
}

inline float take_reads() { uint32_t r = g_reads; g_reads = 0; return (float) r; }
inline float take_isr() { uint32_t r = g_isr; g_isr = 0; return (float) r; }

inline std::string diag_str() {
  uint32_t in = REG_READ(GPIO_IN_REG);
  char s[160];
  snprintf(s, sizeof(s), "SDA=%d SCL=%d %s | posledne citanie %u B | zapisy %u (posl. %u B: %02X %02X)",
           (int) ((in >> B.sda) & 1), (int) ((in >> B.scl) & 1), B.ok ? "OK" : "CHYBA",
           (unsigned) g_last_len, (unsigned) g_writes, (unsigned) g_last_wlen,
           (unsigned) g_last_w[0], (unsigned) g_last_w[1]);
  return std::string(s);
}

}  // namespace iaqemu

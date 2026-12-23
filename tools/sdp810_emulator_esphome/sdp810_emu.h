// sdp810_emu.h – emulacia DVOCH Sensirion SDP810-125Pa (I2C slave 0x25) na jednom ESP32-C3.
// ESPHome, framework arduino. Patri do /config/esphome/ vedla sdp-emu.yaml.
//   Zbernica 1: softverovy I2C slave (prerusenia) SDA=GPIO4, SCL=GPIO5
//   Zbernica 2: softverovy I2C slave (prerusenia) SDA=GPIO6, SCL=GPIO7
//   (Wire slave v ESPHome/arduino na C3 nenabehol -> obe zbernice softverovo)
// Doska rekuperacie taktuje pomaly (~10-15 kHz), co softverovy slave stiha.
// Podla datasheetu SDP8xx-Digital v1.1: CRC-8 poly 0x31 init 0xFF, scale dp 125 Pa = 240,
// teplota scale 200, product number SDP810-125Pa = 0x03020B01. NEOVERENE na skutocnej doske.
#pragma once
#include <Arduino.h>
#include <string>
#include "driver/gpio.h"
#include "soc/gpio_reg.h"
#include "esp_intr_alloc.h"

namespace sdpemu {

static const char *const TAG = "sdp_emu";
static const uint8_t ADDR = 0x25;
static const int16_t SCALE_DP = 240;
static const int16_t SCALE_T = 200;
static const uint32_t PRODUCT_ID = 0x03020B01;

enum Mode : int { IDLE = 0, CONTINUOUS = 1, TRIGGERED = 2, ID_READ = 3, SLEEP = 4 };

struct Dev {
  volatile float pressure = 20.0f;
  volatile float temp = 22.0f;
  volatile int mode = IDLE;
  volatile bool id1 = false;
  volatile uint32_t reads = 0;
  volatile uint16_t last_cmd = 0;
  uint8_t meas[2][9];          // dvojity buffer s nameranou hodnotou
  volatile uint8_t meas_idx = 0;
  uint8_t idr[18];             // odpoved na read product ID
};
static Dev g_dev[2];

// --- log prikazov (z callbackov/ISR -> vypis v poll) ---
#define SDPEMU_LOGN 64
static volatile uint16_t g_log_cmd[SDPEMU_LOGN];
static volatile uint8_t g_log_bus[SDPEMU_LOGN];
static volatile uint8_t g_head = 0, g_tail = 0;

static void IRAM_ATTR log_cmd(uint8_t bus, uint16_t c) {
  uint8_t n = (g_head + 1) % SDPEMU_LOGN;
  if (n != g_tail) {
    g_log_cmd[g_head] = c;
    g_log_bus[g_head] = bus;
    g_head = n;
  }
}

static uint8_t crc8(const uint8_t *d, int n) {
  uint8_t c = 0xFF;
  for (int i = 0; i < n; i++) {
    c ^= d[i];
    for (int b = 0; b < 8; b++) c = (c & 0x80) ? (uint8_t) ((c << 1) ^ 0x31) : (uint8_t) (c << 1);
  }
  return c;
}

static void put_word(uint8_t *buf, int &i, uint16_t w) {
  buf[i] = w >> 8;
  buf[i + 1] = w & 0xFF;
  buf[i + 2] = crc8(&buf[i], 2);
  i += 3;
}

// predpocita odpovede (mimo ISR, bez float v preruseni)
static void rebuild(Dev &d) {
  long dp = lroundf(d.pressure * SCALE_DP);
  if (dp > 32767) dp = 32767;
  if (dp < -32768) dp = -32768;
  long t = lroundf(d.temp * SCALE_T);
  uint8_t nxt = d.meas_idx ^ 1;
  int i = 0;
  put_word(d.meas[nxt], i, (uint16_t) (int16_t) dp);
  put_word(d.meas[nxt], i, (uint16_t) (int16_t) t);
  put_word(d.meas[nxt], i, (uint16_t) SCALE_DP);
  d.meas_idx = nxt;
  i = 0;
  put_word(d.idr, i, PRODUCT_ID >> 16);
  put_word(d.idr, i, PRODUCT_ID & 0xFFFF);
  put_word(d.idr, i, 0x0000);
  put_word(d.idr, i, 0x0000);
  put_word(d.idr, i, 0x1234);
  put_word(d.idr, i, 0x5678);
}

// spracovanie 16-bit prikazu (if-retazec, bez tabuliek vo flash -> bezpecne v ISR)
static void IRAM_ATTR apply_cmd(uint8_t bus, uint16_t cmd) {
  Dev &d = g_dev[bus];
  d.last_cmd = cmd;
  log_cmd(bus, cmd);
  if (cmd == 0x3603 || cmd == 0x3608 || cmd == 0x3615 || cmd == 0x361E) d.mode = CONTINUOUS;
  else if (cmd == 0x3624 || cmd == 0x3726 || cmd == 0x362F || cmd == 0x372D) d.mode = TRIGGERED;
  else if (cmd == 0x3FF9) d.mode = IDLE;
  else if (cmd == 0x3677) d.mode = SLEEP;
  else if (cmd == 0x367C) d.id1 = true;
  else if (cmd == 0xE102) { if (d.id1) d.mode = ID_READ; d.id1 = false; }
}

static inline IRAM_ATTR const uint8_t *resp_ptr(Dev &d, int &len) {
  if (d.mode == ID_READ) { len = 18; return d.idr; }
  len = 9;
  return d.meas[d.meas_idx];
}

static void IRAM_ATTR after_read(Dev &d) {
  d.reads++;
  if (d.mode == ID_READ || d.mode == TRIGGERED) d.mode = IDLE;
}

// ================= Softverovy I2C slave (obe zbernice) =================
enum SwState : uint8_t { S_IDLE, S_ADDR, S_ADDR_ACK, S_WRITE, S_WRITE_ACK, S_READ, S_READ_ACK, S_IGNORE };

struct SwBus {
  uint8_t idx = 0;
  bool ok = false;
  int sda = -1, scl = -1;
  uint32_t sda_bit = 0, scl_bit = 0;
  volatile uint8_t st = S_IDLE;
  volatile bool scl_lvl = true, sda_lvl = true;
  volatile uint8_t bit_cnt = 0, cur = 0, rw = 0;
  volatile uint8_t wbuf[8];
  volatile uint8_t wlen = 0;
  const uint8_t *tx = nullptr;
  volatile int tx_len = 0, tx_idx = 0;
  volatile uint8_t tx_byte = 0;
  volatile bool did_read = false;
  volatile uint32_t isr_count = 0;
};
static SwBus g_sw[2];

// SDA: vystupny latch je trvalo 0; 'low' = zapnut vystup, 'release' = vypnut vystup (vstup, pull-up dosky)
static inline void IRAM_ATTR sda_low(SwBus &B) { REG_WRITE(GPIO_ENABLE_W1TS_REG, B.sda_bit); }
static inline void IRAM_ATTR sda_rel(SwBus &B) { REG_WRITE(GPIO_ENABLE_W1TC_REG, B.sda_bit); }

static inline void IRAM_ATTR sw_out_bit(SwBus &B) {
  if ((B.tx_byte >> (7 - B.bit_cnt)) & 1) sda_rel(B); else sda_low(B);
  B.bit_cnt++;
}

static inline void IRAM_ATTR sw_load_byte(SwBus &B) {
  B.tx_byte = (B.tx_idx < B.tx_len) ? B.tx[B.tx_idx] : 0xFF;
}

static void IRAM_ATTR sw_finish_transfer(SwBus &B) {
  if (B.st == S_WRITE || B.st == S_WRITE_ACK) {
    if (B.wlen >= 2) apply_cmd(B.idx, (B.wbuf[0] << 8) | B.wbuf[1]);
    else log_cmd(B.idx, 0xFFFF);
  }
  if (B.did_read) { after_read(g_dev[B.idx]); B.did_read = false; }
}

static void IRAM_ATTR sw_isr(void *arg) {
  SwBus &B = *(SwBus *) arg;
  uint32_t in = REG_READ(GPIO_IN_REG);
  bool scl = in & B.scl_bit, sda = in & B.sda_bit;
  bool scl_p = B.scl_lvl, sda_p = B.sda_lvl;
  B.scl_lvl = scl;
  B.sda_lvl = sda;
  B.isr_count++;

  if (scl && scl_p) {                       // SCL drzi 1 -> zmena SDA = START/STOP
    if (sda == sda_p) return;
    sw_finish_transfer(B);
    sda_rel(B);
    if (!sda) {                              // START / repeated START
      B.st = S_ADDR; B.bit_cnt = 0; B.cur = 0; B.wlen = 0;
    } else {                                 // STOP
      B.st = S_IDLE;
    }
    return;
  }

  if (scl && !scl_p) {                       // nabezna hrana SCL: master vzorkuje
    switch (B.st) {
      case S_ADDR:
      case S_WRITE:
        if (B.bit_cnt < 8) { B.cur = (B.cur << 1) | (sda ? 1 : 0); B.bit_cnt++; }
        break;
      case S_READ_ACK:
        B.rw = sda ? 2 : 1;               // 2 = master NACK (koniec), 1 = ACK (pokracuj)
        break;
      default: break;
    }
    return;
  }

  if (!scl && scl_p) {                       // dobezna hrana SCL: slave meni SDA
    switch (B.st) {
      case S_ADDR:
        if (B.bit_cnt == 8) {
          if ((B.cur >> 1) == ADDR) {
            B.rw = B.cur & 1;
            sda_low(B);                       // ACK adresy
            B.st = S_ADDR_ACK;
          } else {
            B.st = S_IGNORE;
          }
        }
        break;
      case S_ADDR_ACK: {
        sda_rel(B);
        if (B.rw) {                       // master cita
          int len;
          B.tx = resp_ptr(g_dev[B.idx], len);
          B.tx_len = len; B.tx_idx = 0; B.did_read = true;
          sw_load_byte(B);
          B.bit_cnt = 0;
          sw_out_bit(B);
          B.st = S_READ;
        } else {
          B.st = S_WRITE; B.bit_cnt = 0; B.cur = 0;
        }
        break;
      }
      case S_WRITE:
        if (B.bit_cnt == 8) {
          if (B.wlen < 8) B.wbuf[B.wlen++] = B.cur;
          sda_low(B);                         // ACK bajtu
          B.st = S_WRITE_ACK;
        }
        break;
      case S_WRITE_ACK:
        sda_rel(B);
        B.st = S_WRITE; B.bit_cnt = 0; B.cur = 0;
        break;
      case S_READ:
        if (B.bit_cnt < 8) sw_out_bit(B);
        else { sda_rel(B); B.rw = 0; B.st = S_READ_ACK; }
        break;
      case S_READ_ACK:
        if (B.rw == 1) {                  // master ACK -> dalsi bajt
          B.tx_idx++;
          sw_load_byte(B);
          B.bit_cnt = 0;
          sw_out_bit(B);
          B.st = S_READ;
        } else {
          sda_rel(B);
          B.st = S_IGNORE;                // NACK -> cakaj na STOP
        }
        break;
      default: break;
    }
  }
}

static void sw_begin(uint8_t idx, int sda, int scl) {
  SwBus &B = g_sw[idx];
  B.idx = idx;
  B.sda = sda; B.scl = scl;
  B.sda_bit = 1UL << sda; B.scl_bit = 1UL << scl;
  gpio_config_t c = {};
  c.pin_bit_mask = (1ULL << sda) | (1ULL << scl);
  c.mode = GPIO_MODE_INPUT;                  // na zaciatku len vstup, linky nikdy nedrzime
  c.pull_up_en = GPIO_PULLUP_DISABLE;
  c.pull_down_en = GPIO_PULLDOWN_DISABLE;
  c.intr_type = GPIO_INTR_ANYEDGE;
  gpio_config(&c);
  REG_WRITE(GPIO_OUT_W1TC_REG, B.sda_bit);                 // latch SDA = 0 (pouzije sa len pri ACK/data 0)
  REG_WRITE(GPIO_ENABLE_W1TC_REG, B.sda_bit | B.scl_bit);  // vystupy vypnute = linky uvolnene
  uint32_t in = REG_READ(GPIO_IN_REG);
  B.scl_lvl = in & B.scl_bit;
  B.sda_lvl = in & B.sda_bit;
  esp_err_t e = gpio_install_isr_service(ESP_INTR_FLAG_IRAM | ESP_INTR_FLAG_LEVEL3);
  if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) {
    ESP_LOGW(TAG, "ISR level3 nedostupne (%d), skusam predvolene", e);
    gpio_install_isr_service(ESP_INTR_FLAG_IRAM);
  }
  esp_err_t a = gpio_isr_handler_add((gpio_num_t) sda, sw_isr, &B);
  esp_err_t b = gpio_isr_handler_add((gpio_num_t) scl, sw_isr, &B);
  B.ok = (a == ESP_OK && b == ESP_OK);
  ESP_LOGI(TAG, "Zbernica %u: softverovy slave 0x25 (SDA=%d, SCL=%d) %s", idx + 1, sda, scl, B.ok ? "OK" : "CHYBA");
}

// ================= API pre YAML =================
static const char *cmd_name(uint16_t c) {
  switch (c) {
    case 0x3603: return "start continuous MASS FLOW, avg";
    case 0x3608: return "start continuous MASS FLOW, no avg";
    case 0x3615: return "start continuous DIFF PRESSURE, avg";
    case 0x361E: return "start continuous DIFF PRESSURE, no avg";
    case 0x3624: return "triggered MASS FLOW";
    case 0x3726: return "triggered MASS FLOW (clock stretch)";
    case 0x362F: return "triggered DIFF PRESSURE";
    case 0x372D: return "triggered DIFF PRESSURE (clock stretch)";
    case 0x3FF9: return "stop continuous";
    case 0x3677: return "sleep";
    case 0x367C: return "read product ID 1/2";
    case 0xE102: return "read product ID 2/2";
    case 0xFFFF: return "zapis bez prikazu";
    default: return "NEZNAMY";
  }
}

inline void begin(int sda1, int scl1, int sda2, int scl2) {
  rebuild(g_dev[0]);
  rebuild(g_dev[1]);
  sw_begin(0, sda1, scl1);
  sw_begin(1, sda2, scl2);
}

// bus: 1 alebo 2
inline void set_pressure(int bus, float pa) { Dev &d = g_dev[bus - 1]; d.pressure = pa; rebuild(d); }
inline void set_temp(float c) {
  for (auto &d : g_dev) { d.temp = c; rebuild(d); }
}

inline void poll() {
  while (g_tail != g_head) {
    uint16_t c = g_log_cmd[g_tail];
    uint8_t b = g_log_bus[g_tail];
    g_tail = (g_tail + 1) % SDPEMU_LOGN;
    ESP_LOGI(TAG, "zbernica %u: prikaz 0x%04X  %s", b + 1, c, cmd_name(c));
  }
}

inline float take_reads(int bus) {
  Dev &d = g_dev[bus - 1];
  uint32_t r = d.reads;
  d.reads = 0;
  return (float) r;
}

inline float take_isr_count(int bus) {
  SwBus &B = g_sw[bus - 1];
  uint32_t r = B.isr_count;
  B.isr_count = 0;
  return (float) r;
}

inline std::string last_cmd_str(int bus) {
  uint16_t c = g_dev[bus - 1].last_cmd;
  char s[64];
  snprintf(s, sizeof(s), "0x%04X %s", (unsigned) c, cmd_name(c));
  return std::string(s);
}

// diagnostika: urovne pinov (1 = 3,3 V cez pull-up dosky, 0 = GND/nezapojene) a stav slave
inline std::string diag_str() {
  uint32_t in = REG_READ(GPIO_IN_REG);
  uint32_t en = REG_READ(GPIO_ENABLE_REG);
  char s[128];
  snprintf(s, sizeof(s), "SDA1=%d SCL1=%d SDA2=%d SCL2=%d | ESP drzi SDA1:%d SDA2:%d | Z1:%s Z2:%s",
           (int) ((in >> g_sw[0].sda) & 1), (int) ((in >> g_sw[0].scl) & 1),
           (int) ((in >> g_sw[1].sda) & 1), (int) ((in >> g_sw[1].scl) & 1),
           (int) ((en >> g_sw[0].sda) & 1), (int) ((en >> g_sw[1].sda) & 1),
           g_sw[0].ok ? "OK" : "CHYBA", g_sw[1].ok ? "OK" : "CHYBA");
  return std::string(s);
}

}  // namespace sdpemu

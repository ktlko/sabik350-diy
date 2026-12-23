// Pasivny I2C sniffer pre ESP32-C3 (Arduino IDE, doska "ESP32C3 Dev Module",
// "USB CDC On Boot: Enabled"). Iba pocuva SDA/SCL, nic nevysiela.
// Vypisuje adresu, R/W, ACK/NACK a datove bajty kazdej transakcie.
//
// Zapojenie: GND ESP <-> GND konektora, SDA_PIN/SCL_PIN <-> signalove piny.
// NAJPRV multimetrom zmeraj napatie na pinoch: ESP32-C3 znesie max 3,3 V!
// Ak je na zbernici 5 V, pouzi level shifter alebo delic.
// Ak na linkach nie je napatie (pull-upy su len na snimaci), daj externe
// 4,7 kOhm z kazdej linky na 3,3 V ESP, inak doska nevie vyslat ani adresu.

#include <Arduino.h>
#include "soc/gpio_reg.h"

#define SDA_PIN 4
#define SCL_PIN 5

static inline uint32_t rd() { return REG_READ(GPIO_IN_REG); }
#define SDA_M (1UL << SDA_PIN)
#define SCL_M (1UL << SCL_PIN)

struct Txn { uint8_t bytes[16]; uint8_t acks[16]; uint8_t n; };

void setup() {
  Serial.begin(115200);
  pinMode(SDA_PIN, INPUT);
  pinMode(SCL_PIN, INPUT);
  delay(2000);
  Serial.println("I2C sniffer ready. Teraz zapni / resetni rekuperaciu.");
}

// Zachyti jednu transakciu: caka na START, cita bajty po STOP / repeated START.
// Vrati false, ak do ~2 s nepride START (aby sa dal vypisat "ziadna komunikacia").
static bool capture(Txn &t) {
  t.n = 0;
  uint32_t s = rd();
  uint32_t guard = 0;
  for (;;) {                                   // START: SDA 1->0 pocas SCL = 1
    uint32_t v = rd();
    if ((s & SDA_M) && !(v & SDA_M) && (v & SCL_M)) break;
    s = v;
    if (++guard > 40000000UL) return false;
  }
  for (;;) {
    uint16_t b = 0;
    for (int bit = 0; bit < 9; bit++) {
      uint32_t v, t0 = 0;
      while ((v = rd()) & SCL_M) { if (++t0 > 4000000UL) return true; }  // SCL low
      while (!((v = rd()) & SCL_M)) { if (++t0 > 4000000UL) return true; } // SCL rise
      uint32_t sda = v & SDA_M;
      b = (b << 1) | (sda ? 1 : 0);
      while ((v = rd()) & SCL_M) {             // pocas SCL high
        if ((v & SDA_M) != sda) {              // zmena SDA = STOP / rep. START
          if (bit == 0) return true;
          sda = v & SDA_M;
        }
      }
    }
    if (t.n < 16) { t.bytes[t.n] = b >> 1; t.acks[t.n] = !(b & 1); t.n++; }
  }
}

void loop() {
  Txn t;
  noInterrupts();
  bool ok = capture(t);
  interrupts();
  if (!ok) { Serial.printf("SDA=%d SCL=%d  (ziadny START)\n", !!(rd() & SDA_M), !!(rd() & SCL_M)); return; }
  if (t.n == 0) return;
  uint8_t a = t.bytes[0];
  Serial.printf("%8lu ms  addr 0x%02X %s %s |", millis(), a >> 1, (a & 1) ? "R" : "W",
                t.acks[0] ? "ACK " : "NACK");
  for (int i = 1; i < t.n; i++) Serial.printf(" %02X%s", t.bytes[i], t.acks[i] ? "" : "n");
  Serial.println();
}

/*
  SDP810-125Pa emulator pre ESP32-C3 (TESTOVACI firmware)
  -------------------------------------------------------
  ESP sa na I2C zbernici rekuperacie ohlasi ako Sensirion SDP810-125Pa
  (adresa 0x25), posiela doske hodnotu diferencneho tlaku, ktoru nastavis
  cez seriovy monitor, a vypisuje KAZDY prikaz, ktory doska posle.

  Jeden ESP = jeden snimac = jedna zbernica. Na obe zbernice treba 2 ESP
  s tymto istym firmwarom (ESP32-C3 ma len jeden I2C radic).

  Arduino IDE: doska "ESP32C3 Dev Module", USB CDC On Boot: Enabled,
  balik esp32 od Espressif verzia 3.x. Seriovy monitor 115200, koniec riadku "Newline".

  Zapojenie (napajanie ESP z USB notebooku, NIE z J34):
    ESP GND    -> J34 pin 3 (GND)
    ESP GPIO4  -> SDA (J14 pin 2 = zbernica 1, J14 pin 4 = zbernica 2)
    ESP GPIO5  -> SCL (J14 pin 1 = zbernica 1, J14 pin 3 = zbernica 2)
    DETECT: J34 pin 2 -> 1 kOhm -> J34 pin 1 (ako pri teste)
  Pull-upy su na doske, ESP 3V3 nikam nepripajaj.

  Prikazy v seriovom monitore:
    p 20.5   -> doska bude dostavat tlak 20.5 Pa
    t 22     -> teplota 22 °C
    ?        -> vypis stav

  POZOR: pevna hodnota tlaku = regulacia ventilatorov nema skutocnu
  spatnu vazbu (moze ich vytocit na min/max). Len kratky test pod dohladom.

  Udaje podla datasheetu SDP8xx-Digital v1.1 (04/2019):
  adresa 0x25, CRC-8 poly 0x31 init 0xFF, scale factor dp pre 125 Pa = 240,
  teplota scale 200, product number SDP810-125Pa = 0x03020B01.
  Firmware NIE JE overeny na skutocnej doske.
*/
#include <Wire.h>

#define I2C_ADDR   0x25
#define SDA_PIN    4
#define SCL_PIN    5

static const int16_t  SCALE_DP   = 240;          // SDP810-125Pa
static const int16_t  SCALE_T    = 200;
static const uint32_t PRODUCT_ID = 0x03020B01;   // SDP810-125Pa
static const uint8_t  SERIAL_NO[8] = {0x00,0x00,0x00,0x00,0x12,0x34,0x56,0x78};

volatile float pressurePa = 20.0f;
volatile float tempC      = 22.0f;

enum Mode { IDLE, CONTINUOUS, TRIGGERED, ID_READ, SLEEP };
volatile Mode mode = IDLE;
volatile bool idCmd1 = false;           // prijaty 0x367C, caka sa 0xE102

// log z callbacku -> vypis v loop()
#define LOGN 64
volatile uint16_t logCmd[LOGN];
volatile uint32_t logT[LOGN];
volatile uint8_t  logHead = 0, logTail = 0;
volatile uint32_t readCount = 0;

static uint8_t crc8(const uint8_t *d, int n) {
  uint8_t c = 0xFF;
  for (int i = 0; i < n; i++) {
    c ^= d[i];
    for (int b = 0; b < 8; b++) c = (c & 0x80) ? (uint8_t)((c << 1) ^ 0x31) : (uint8_t)(c << 1);
  }
  return c;
}

static void putWord(uint8_t *buf, int &i, uint16_t w) {
  buf[i] = w >> 8; buf[i + 1] = w & 0xFF; buf[i + 2] = crc8(&buf[i], 2); i += 3;
}

static int buildResponse(uint8_t *buf) {
  int i = 0;
  if (mode == ID_READ) {
    putWord(buf, i, PRODUCT_ID >> 16);
    putWord(buf, i, PRODUCT_ID & 0xFFFF);
    for (int k = 0; k < 8; k += 2) putWord(buf, i, (SERIAL_NO[k] << 8) | SERIAL_NO[k + 1]);
    return i;                                   // 18 bajtov
  }
  int32_t dp = lroundf(pressurePa * SCALE_DP);
  if (dp > 32767) dp = 32767;
  if (dp < -32768) dp = -32768;
  int32_t t = lroundf(tempC * SCALE_T);
  putWord(buf, i, (uint16_t)(int16_t)dp);
  putWord(buf, i, (uint16_t)(int16_t)t);
  putWord(buf, i, (uint16_t)SCALE_DP);
  return i;                                     // 9 bajtov
}

static void logIt(uint16_t cmd) {
  uint8_t n = (logHead + 1) % LOGN;
  if (n != logTail) { logCmd[logHead] = cmd; logT[logHead] = millis(); logHead = n; }
}

void onReceive(int len) {
  uint8_t b[8]; int n = 0;
  while (Wire.available() && n < 8) b[n++] = Wire.read();
  while (Wire.available()) Wire.read();
  if (n < 2) { logIt(0xFFFF); return; }
  uint16_t cmd = (b[0] << 8) | b[1];
  logIt(cmd);
  switch (cmd) {
    case 0x3603: case 0x3608: case 0x3615: case 0x361E: mode = CONTINUOUS; break;
    case 0x3624: case 0x3726: case 0x362F: case 0x372D: mode = TRIGGERED;  break;
    case 0x3FF9: mode = IDLE;  break;
    case 0x3677: mode = SLEEP; break;
    case 0x367C: idCmd1 = true; break;
    case 0xE102: if (idCmd1) mode = ID_READ; idCmd1 = false; break;
    default: break;
  }
}

void onRequest() {
  uint8_t buf[18];
  int n = buildResponse(buf);
  Wire.write(buf, n);
  readCount++;
  if (mode == ID_READ || mode == TRIGGERED) mode = IDLE;
}

static const char *cmdName(uint16_t c) {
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
    case 0x367C: return "read product ID (1/2)";
    case 0xE102: return "read product ID (2/2)";
    case 0xFFFF: return "zapis bez prikazu (adresa/1 bajt)";
    default:     return "NEZNAMY";
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("\nSDP810-125Pa emulator, adresa 0x25");
  Wire.onReceive(onReceive);
  Wire.onRequest(onRequest);
  if (!Wire.begin((uint8_t)I2C_ADDR, SDA_PIN, SCL_PIN, 100000))
    Serial.println("CHYBA: Wire.begin slave zlyhal");
  Serial.println("Prikazy: p <Pa>, t <C>, ?");
}

void loop() {
  while (logTail != logHead) {
    uint16_t c = logCmd[logTail]; uint32_t t = logT[logTail];
    logTail = (logTail + 1) % LOGN;
    Serial.printf("%8lu ms  cmd 0x%04X  %s\n", (unsigned long)t, c, cmdName(c));
  }
  static uint32_t lastRc = 0, lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    lastPrint = millis();
    Serial.printf("[stav] mode=%d  citani za 5 s: %lu  p=%.2f Pa  t=%.1f C\n",
                  (int)mode, (unsigned long)(readCount - lastRc), pressurePa, tempC);
    lastRc = readCount;
  }
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n'); s.trim();
    if (s.startsWith("p ")) pressurePa = s.substring(2).toFloat();
    else if (s.startsWith("t ")) tempC = s.substring(2).toFloat();
    Serial.printf("p=%.2f Pa  t=%.1f C  mode=%d\n", pressurePa, tempC, (int)mode);
  }
}

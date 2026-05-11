#include <ELECHOUSE_CC1101_SRC_DRV.h>

const char BEACON_ID[] = "AN23X";

unsigned long lastSend = 0;
unsigned long intervalMs = 5000;  // базовый интервал

void setup() {

  Serial.begin(9600);

  ELECHOUSE_cc1101.Init();

  ELECHOUSE_cc1101.setMHZ(433.920);

  ELECHOUSE_cc1101.setModulation(2);  // GFSK
  ELECHOUSE_cc1101.setDRate(2.4);     // 2.4 kbps — стабильнее всего
  ELECHOUSE_cc1101.setDeviation(2.5);
  ELECHOUSE_cc1101.setChannel(0);
  ELECHOUSE_cc1101.setSyncMode(2);  // 16/16 sync word
  ELECHOUSE_cc1101.setSyncWord(0xD3, 0x91);

  ELECHOUSE_cc1101.setCrc(1);
  ELECHOUSE_cc1101.setManchester(0);
  ELECHOUSE_cc1101.setPA(10);

  ELECHOUSE_cc1101.setPktFormat(0);     // Normal mode
  ELECHOUSE_cc1101.setLengthConfig(1);  // Variable packet length
  ELECHOUSE_cc1101.setPacketLength(16);

  ELECHOUSE_cc1101.SetTx();

  randomSeed(analogRead(A0));  // чтобы интервал «гулял»
}

void loop() {
  unsigned long now = millis();

  if (now - lastSend >= intervalMs) {
    ELECHOUSE_cc1101.SendData((byte*)BEACON_ID, strlen(BEACON_ID));

    lastSend = now;

    // Новый случайный интервал 2.0–8.0 сек
    //intervalMs = random(2000, 8000);

    Serial.print("SEND: ");
    Serial.print(BEACON_ID);
    Serial.print("/");
    Serial.println(strlen(BEACON_ID));
  }
}
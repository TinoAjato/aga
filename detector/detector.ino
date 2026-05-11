#include <ELECHOUSE_CC1101_SRC_DRV.h>

struct Beacon {
  char type[3];   // "AN" + \0
  uint8_t id;     // 0–99
};

// --- парсер ---
bool parseBeacon(const char* msg, int len, Beacon &b) {

  if (len != 5) return false;

  if (msg[0] != 'A' || msg[1] != 'N') return false;
  if (msg[2] < '0' || msg[2] > '9') return false;
  if (msg[3] < '0' || msg[3] > '9') return false;
  if (msg[4] != 'X') return false;

  b.type[0] = 'A';
  b.type[1] = 'N';
  b.type[2] = '\0';

  b.id = (msg[2] - '0') * 10 + (msg[3] - '0');

  return true;
}

// --- расстояние по RSSI ---
float rssiToDistance(int rssi) {
  float txPower = -27.0;
  float n = 2.0;
  return pow(10.0, (txPower - rssi) / (10.0 * n));
}

void setup() {
  Serial.begin(9600);

  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setMHZ(433.920);

  ELECHOUSE_cc1101.setModulation(2);
  ELECHOUSE_cc1101.setDRate(2.4);
  ELECHOUSE_cc1101.setDeviation(2.5);
  ELECHOUSE_cc1101.setChannel(0);
  ELECHOUSE_cc1101.setSyncMode(2);
  ELECHOUSE_cc1101.setSyncWord(0xD3, 0x91);

  ELECHOUSE_cc1101.setCrc(1);
  ELECHOUSE_cc1101.setManchester(0);
  ELECHOUSE_cc1101.setPA(10);

  ELECHOUSE_cc1101.setPktFormat(0);
  ELECHOUSE_cc1101.setLengthConfig(1);
  ELECHOUSE_cc1101.setPacketLength(16);

  ELECHOUSE_cc1101.SetRx();
  Serial.println("RX START");
}

void loop() {

  if (ELECHOUSE_cc1101.CheckReceiveFlag()) {

    int rssi = ELECHOUSE_cc1101.getRssi();
    if (rssi < -70) {
      ELECHOUSE_cc1101.SetRx();
      return;
    }

    byte buffer[32];
    char raw[6];
    Beacon beacon;

    byte len = ELECHOUSE_cc1101.ReceiveData(buffer);

    // перевод в строку
    for (int i = 0; i < len && i < 5; i++) {
      raw[i] = (char)buffer[i];
    }
    raw[len] = '\0';

    if (!parseBeacon(raw, len, beacon)) {
      ELECHOUSE_cc1101.SetRx();
      return;
    }

    int lqi = ELECHOUSE_cc1101.getLqi();
    float dist = rssiToDistance(rssi);

    Serial.print("TYPE: ");
    Serial.print(beacon.type);

    Serial.print(" | ID: ");
    Serial.print(beacon.id);

    Serial.print(" | RSSI: ");
    Serial.print(rssi);

    Serial.print(" | LQI: ");
    Serial.print(lqi);

    Serial.print(" | DIST ~ ");
    Serial.print(dist, 2);
    Serial.println(" m");

    ELECHOUSE_cc1101.SetRx();
  }
}
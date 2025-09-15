#include <Sodaq_RN2483.h>
#include <Sodaq_UBlox_GPS.h>
#include <TheThingsNetwork.h>

// Serial interfaces
#define debugSerial SerialUSB
#define loraSerial Serial1

// GPIO and analog
#define GPS_ENABLE 18
#define LORA_RESET -1
#define BATTERY_PIN A7
#define VOLTAGE_DIVIDER_RATIO 2.0

// TTN OTAA credentials
const uint8_t devEUI[8]  = { 0x00, 0x04, 0xA3, 0x0B, 0x00, 0xEF, 0xE0, 0xC6 };
const uint8_t appEUI[8]  = { 0xE7, 0x0B, 0x3D, 0x57, 0xED, 0x00, 0x00, 0x00 };
const uint8_t appKey[16] = { 0x5B, 0x59, 0xDB, 0x5D, 0x87, 0x85, 0x4E, 0x07, 0x17, 0xBF, 0x18, 0x12, 0xE5, 0xD5, 0xEA, 0x39 };

float readBatteryVoltage() {
  int adc = analogRead(BATTERY_PIN);
  float voltage = (adc / 1023.0) * 3.3 * VOLTAGE_DIVIDER_RATIO;
  return voltage;
}

void setup() {
  debugSerial.begin(57600);
  loraSerial.begin(LoRaBee.getDefaultBaudRate());
  while (!debugSerial);

  debugSerial.println(F("🚀 Booting SODAQ ONE GPS Tracker..."));

  pinMode(GPS_ENABLE, OUTPUT);
  digitalWrite(GPS_ENABLE, HIGH);
  delay(1000);

  sodaq_gps.init(GPS_ENABLE);
  sodaq_gps.setDiag(debugSerial);

  debugSerial.println(F("🔐 Joining TTN..."));
  if (!LoRaBee.initOTA(loraSerial, devEUI, appEUI, appKey, true, LORA_RESET)) {
    debugSerial.println(F("❌ OTAA join failed!"));
    while (true);
  }

  debugSerial.println(F("✅ Successfully joined TTN!"));
}

void loop() {
  debugSerial.println(F("📡 Attempting GPS fix..."));

  if (sodaq_gps.scan(true, 20000)) {
    float lat = sodaq_gps.getLat();
    float lon = sodaq_gps.getLon();
    float alt = sodaq_gps.getAlt();
    float spd = sodaq_gps.getSpeed();
    float batt = readBatteryVoltage();

    debugSerial.print(F("📍 Lat: ")); debugSerial.print(lat, 6);
    debugSerial.print(F(" | Lon: ")); debugSerial.print(lon, 6);
    debugSerial.print(F(" | Alt: ")); debugSerial.print(alt);
    debugSerial.print(F(" | Spd: ")); debugSerial.print(spd);
    debugSerial.print(F(" | Batt: ")); debugSerial.println(batt);

    // Prepare 20-byte payload (5 floats)
    uint8_t payload[20];
    memcpy(payload,      &lat, 4);
    memcpy(payload + 4,  &lon, 4);
    memcpy(payload + 8,  &alt, 4);
    memcpy(payload + 12, &spd, 4);
    memcpy(payload + 16, &batt, 4);

    if (LoRaBee.send(1, payload, sizeof(payload))) {
      debugSerial.println(F("✅ Payload sent to TTN!"));
    } else {
      debugSerial.println(F("⚠️ Failed to send payload."));
    }
  } else {
    debugSerial.println(F("⌛ No GPS fix. Trying again in 30s..."));
  }

  delay(30000);
}

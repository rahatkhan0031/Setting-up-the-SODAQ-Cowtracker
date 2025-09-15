#include <Sodaq_RN2483.h>
#include <Sodaq_UBlox_GPS.h>
#include <TheThingsNetwork.h>

// Serial interfaces
#define debugSerial SerialUSB
#define loraSerial Serial1

// GPIO definitions
#define GPS_ENABLE 18     // GPS Enable pin on SODAQ ONE v3
#define LORA_RESET -1     // Not used for RN2483

// TTN OTAA credentials
const uint8_t devEUI[8]  = { 0x00, 0x04, 0xA3, 0x0B, 0x00, 0xEF, 0xE0, 0xC6 }; 
const uint8_t appEUI[8]  = { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11 }; 
const uint8_t appKey[16] = { 0x9B, 0xEC, 0x24, 0x04, 0xE1, 0x93, 0xAB, 0x25,
                             0x82, 0x15, 0xC5, 0xFA, 0x90, 0x41, 0x45, 0xB2 };

void setup() {
  debugSerial.begin(57600);
  loraSerial.begin(LoRaBee.getDefaultBaudRate());
  while (!debugSerial);

  debugSerial.println(F("🚀 Booting SODAQ ONE GPS Tracker..."));

  // Enable GPS
  pinMode(GPS_ENABLE, OUTPUT);
  digitalWrite(GPS_ENABLE, HIGH);
  delay(1000);

  sodaq_gps.init(GPS_ENABLE);
  sodaq_gps.setDiag(debugSerial); // Optional: print NMEA

  // LoRa join (OTAA)
  debugSerial.println(F("🔐 Joining TTN..."));
  if (!LoRaBee.initOTA(loraSerial, devEUI, appEUI, appKey, true, LORA_RESET)) {
    debugSerial.println(F("❌ OTAA join failed!"));
    while (true); // Halt here if joining fails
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

    debugSerial.print(F("📍 Lat: ")); debugSerial.print(lat, 6);
    debugSerial.print(F(" | Lon: ")); debugSerial.print(lon, 6);
    debugSerial.print(F(" | Alt: ")); debugSerial.print(alt);
    debugSerial.print(F(" | Spd: ")); debugSerial.println(spd);

    // Prepare 16-byte payload (4 floats)
    uint8_t payload[16];
    memcpy(payload,      &lat, 4);
    memcpy(payload + 4,  &lon, 4);
    memcpy(payload + 8,  &alt, 4);
    memcpy(payload + 12, &spd, 4);

    if (LoRaBee.send(1, payload, sizeof(payload))) {
      debugSerial.println(F("✅ Payload sent to TTN!"));
    } else {
      debugSerial.println(F("⚠️ Failed to send payload."));
    }
  } else {
    debugSerial.println(F("⌛ No GPS fix. Trying again in 30s..."));
  }

  delay(30000); // Wait 30 seconds before next try
}

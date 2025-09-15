#include <TinyGPS++.h>

TinyGPSPlus gps;

void setup() {
  SerialUSB.begin(115200);   // USB serial for output
  Serial1.begin(57600);       // GPS module on Serial1 (pins 13/14 on SODAQ ONE v3)
  SerialUSB.println("SODAQ ONE v3 GPS Tracker Starting...");
}

void loop() {
  // Read data from GPS and encode
  while (Serial1.available() > 0) {
    gps.encode(Serial1.read());
  }

  // If we have a valid fix, print info
  if (gps.location.isValid() && gps.time.isValid() && gps.date.isValid()) {
    float lat = gps.location.lat();
    float lon = gps.location.lng();
    int year = gps.date.year();
    int month = gps.date.month();
    int day = gps.date.day();
    int hour = gps.time.hour();
    int minute = gps.time.minute();
    int second = gps.time.second();

    SerialUSB.print("Location: ");
    SerialUSB.print(lat, 6);
    SerialUSB.print(", ");
    SerialUSB.print(lon, 6);

    SerialUSB.print("  Date: ");
    SerialUSB.print(year);
    SerialUSB.print("-");
    SerialUSB.print(month);
    SerialUSB.print("-");
    SerialUSB.print(day);

    SerialUSB.print("  Time: ");
    SerialUSB.print(hour);
    SerialUSB.print(":");
    SerialUSB.print(minute);
    SerialUSB.print(":");
    SerialUSB.println(second);

    SerialUSB.print("Google Maps: ");
    SerialUSB.print("https://maps.google.com/?q=");
    SerialUSB.print(lat, 6);
    SerialUSB.print(",");
    SerialUSB.println(lon, 6);

    SerialUSB.println();
    delay(2000); // Print every 2 seconds
  } else {
    SerialUSB.println("Waiting for GPS fix...");
    delay(1000);
  }
}

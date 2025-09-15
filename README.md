SODAQ CowTracker

The SODAQ CowTracker is an Arduino-based project designed for real-time cattle monitoring. It uses the SODAQ ONE board with GPS and LoRaWAN connectivity to track the position, speed, and status of cows. Data is transmitted via The Things Network (TTN) and can be exported or visualized for smart farming and livestock management applications.

Features :

1. Real-time GPS tracking (latitude, longitude, altitude).
2. LoRaWAN communication using RN2483 module.
3. Integration with The Things Network (TTN) for cloud connectivity.
4. Data export for further analysis (CSV, dashboards, or external platforms).
5. Flexible Arduino sketches for testing (GPS, OTAA join, EUI, etc.).
6. Low-power operation suitable for outdoor livestock environments.

Repository Structure :

sketch_SODAQ → Base Arduino sketch.
sketch_SODAQ_EUI → Example for device EUI handling.
sketch_SODAQ_GPS → GPS data acquisition.
sketch_SODAQ_OTAA_Join → LoRaWAN OTAA join example.
sketch_SODAQ_Test_one → Initial testing sketch.
sketch_SODAQ_Test_Two → Extended testing sketch.

Hardware Requirements :

1. SODAQ ONE board (with GPS + LoRa antenna).
2. LiPo Battery.
3. LoRaWAN Gateway (e.g., LORIX One or equivalent).
4. USB cable for programming.

Software Requirements :

1. Arduino IDE
2. SODAQ Libraries
3. LoRaWAN credentials from The Things Network

Setup Instructions :

1. Open the Arduino IDE and install required libraries:
   a. Sodaq_RN2483
   b. Sodaq_UBlox_GPS
2. Connect the SODAQ ONE board via USB.
3. Select and upload a sketch (e.g., sketch_SODAQ_OTAA_Join).
4. Register the device in TTN Console (using OTAA).
5. View live GPS and sensor data in TTN or export it for analysis.

Applications :

1. Smart farming and precision livestock management.
2. Animal behavior and movement studies.
3. Research in outdoor animal tracking systems.

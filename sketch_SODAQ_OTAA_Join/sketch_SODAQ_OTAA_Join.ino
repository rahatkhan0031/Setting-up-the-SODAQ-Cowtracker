#include <TheThingsNetwork.h>
#include <Sodaq_RN2483.h>

#define loraSerial Serial1     // Connected to RN2483 LoRa module
#define debugSerial SerialUSB  // USB debug output

#define freqPlan TTN_FP_EU868

// TTN credentials
const char *appEui = "E70B3D57ED000000";
const char *appKey = "5B59DB5D87854E0717BF1812E5D5EA39";

TheThingsNetwork ttn(loraSerial, debugSerial, freqPlan);

void setup()
{
  debugSerial.begin(57600);
  loraSerial.begin(57600);

  while (!debugSerial); // Wait for USB serial

  debugSerial.println("-- STATUS");
  debugSerial.println("Initializing...");

  // Reset LoRa module
  ttn.reset();

  debugSerial.println("-- JOIN");
  // OTAA Join using AppEUI and AppKey
  ttn.join(appEui, appKey);
}

void loop()
{
  debugSerial.println("-- LOOP");

  // Send a test payload
  uint8_t payload[] = {0x01, 0x02, 0x03};
  ttn.sendBytes(payload, sizeof(payload));

  delay(10000);  // Wait 10 seconds
}

/*
  Why your ESP32 analogRead returns garbage when WiFi is on
  EngTecks - https://github.com/ZaRedBlade/EngTecks-ESP32-Projects

  Board: ESP32 DevKit (classic ESP32, ESP32-WROOM-32)
  Core:  arduino-esp32 3.x

  Wire the same signal to both pins so the two readings are comparable:
    signal (0 - 3.3 V) -> GPIO34  (ADC1 channel 6)
    signal (0 - 3.3 V) -> GPIO27  (ADC2 channel 7)
    GND                -> GND
  Do not exceed 3.3 V on either pin.

  What you should see: both pins agree while the radio is off. Once the
  station connects, the ADC2 pin reads 0 or jumps around while ADC1 keeps
  reading the real voltage. That is not your sensor and not your wiring.
*/

#include <WiFi.h>

const int PIN_ADC1 = 34;   // ADC1 channel 6 - usable while Wi-Fi runs
const int PIN_ADC2 = 27;   // ADC2 channel 7 - shared with the Wi-Fi driver

const char *WIFI_SSID = "YOUR_WIFI";
const char *WIFI_PASS = "YOUR_PASSWORD";

void report(const char *when) {
  int a1 = analogRead(PIN_ADC1);
  int a2 = analogRead(PIN_ADC2);
  Serial.printf("%-12s ADC1/GPIO34 = %4d    ADC2/GPIO27 = %4d\n", when, a1, a2);
}

void setup() {
  Serial.begin(115200);
  delay(400);
  analogReadResolution(12);              // 0 - 4095
  analogSetPinAttenuation(PIN_ADC1, ADC_11db);   // full 0 - 3.3 V range
  analogSetPinAttenuation(PIN_ADC2, ADC_11db);

  Serial.println();
  Serial.println("EngTecks - ADC1 vs ADC2 with the radio on and off");

  report("radio off");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("connecting");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();
  Serial.println(WiFi.status() == WL_CONNECTED ? "connected" : "no connection, radio is still on");

  report("radio on");
}

void loop() {
  report("loop");
  delay(1000);
}

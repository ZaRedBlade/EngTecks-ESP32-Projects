/*
  Why your ESP32 analogRead returns garbage when WiFi is on
  EngTecks - https://github.com/ZaRedBlade/EngTecks-ESP32-Projects

  The comparison board: Arduino Uno (ATmega328P).

  Wire the same signal to both analog pins:
    signal (0 - 5 V) -> A0
    signal (0 - 5 V) -> A1
    GND              -> GND

  The Uno has one ADC with a six channel multiplexer in front of it and no
  radio, so nothing preempts a conversion. Both pins read the same voltage,
  all day, with no special handling. This is why a sketch that works on an
  Uno can fail on an ESP32 with Wi-Fi turned on.
*/

const int SIGNAL_PIN_A0 = A0;
const int SIGNAL_PIN_A1 = A1;

void report(const char *when) {
  int a0 = analogRead(SIGNAL_PIN_A0);
  int a1 = analogRead(SIGNAL_PIN_A1);
  Serial.print(when);
  Serial.print("  A0 = ");
  Serial.print(a0);
  Serial.print("   A1 = ");
  Serial.println(a1);
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ;
  }
  Serial.println();
  Serial.println("EngTecks - Uno reference, one ADC, no radio");
  report("start");
}

void loop() {
  report("loop");
  delay(1000);
}

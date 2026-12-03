/*
   TaskScheduler tutorial 10, sketch 1 of 2: a loop that never rests

   Job: one time each second read a sensor and flash an LED for 20 ms.
   The device runs from a battery.

   This sketch shows the problem: the work takes a small part of each
   second, but loop() runs all the time and the processor never sleeps.
   The sketch prints how many times loop() ran in the last second.

   Board:   Arduino Uno or compatible
   Wiring:  a signal on A0 (the sketch also runs with nothing connected)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-10-Save-power-on-a-battery-device
*/

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t SIGNAL_PIN = A0;

const unsigned long READ_MS  = 1000;
const unsigned long FLASH_MS = 20;

unsigned long lastRead = 0;
unsigned long ledOnAt  = 0;
bool          ledOn    = false;
unsigned long passes   = 0;            // number of loop() runs in this second

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  unsigned long now = millis();
  passes++;

  // Job 1: read the sensor and start the flash, one time each second
  if (now - lastRead >= READ_MS) {
    lastRead = now;
    int value = analogRead(SIGNAL_PIN);
    digitalWrite(LED_PIN, HIGH);
    ledOn = true;
    ledOnAt = now;
    Serial.print(F("value: "));
    Serial.print(value);
    Serial.print(F("  loop passes in the last second: "));
    Serial.println(passes);
    passes = 0;
  }

  // Job 2: end the flash
  if (ledOn && now - ledOnAt >= FLASH_MS) {
    ledOn = false;
    digitalWrite(LED_PIN, LOW);
  }
}

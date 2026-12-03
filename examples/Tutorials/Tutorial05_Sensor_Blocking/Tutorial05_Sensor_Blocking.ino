/*
   TaskScheduler tutorial 5, sketch 1 of 2: a sensor function that waits

   Job: read a soil moisture probe every 2 seconds. The probe gets power
   from a pin only for the reading, and needs 100 ms to settle.
   A heartbeat LED changes state every 50 ms at the same time.

   This sketch shows the problem. It does NOT use TaskScheduler.
   loop() uses millis() correctly, but readProbe() hides a delay().
   The sketch prints the longest time between two LED changes.

   Board:   Arduino Uno or compatible
   Wiring:  probe power to pin 7, probe output to A0 (the sketch also runs
            with nothing connected: the reading is then a random value)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-05-Read-a-slow-sensor-without-delay
*/

const uint8_t LED_PIN         = LED_BUILTIN;
const uint8_t PROBE_POWER_PIN = 7;
const uint8_t PROBE_PIN       = A0;

const unsigned long HEARTBEAT_MS    = 50;
const unsigned long PROBE_PERIOD_MS = 2000;
const unsigned long PROBE_SETTLE_MS = 100;

unsigned long lastHeartbeat = 0;
unsigned long lastProbe     = 0;
unsigned long lastChange    = 0;       // time of the last LED change
unsigned long longestGap    = 0;       // longest time between two LED changes
bool          ledOn         = false;

// A typical sensor function: the delay() is inside, the caller does not see it
int readProbe() {
  digitalWrite(PROBE_POWER_PIN, HIGH);
  delay(PROBE_SETTLE_MS);              // all other jobs stop for 100 ms
  int value = analogRead(PROBE_PIN);
  digitalWrite(PROBE_POWER_PIN, LOW);
  return value;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PROBE_POWER_PIN, OUTPUT);
  lastChange = millis();
}

void loop() {
  unsigned long now = millis();

  // Job 1: heartbeat LED
  if (now - lastHeartbeat >= HEARTBEAT_MS) {
    lastHeartbeat = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    if (now - lastChange > longestGap) longestGap = now - lastChange;
    lastChange = now;
  }

  // Job 2: probe
  if (now - lastProbe >= PROBE_PERIOD_MS) {
    lastProbe = now;
    int value = readProbe();
    Serial.print(F("probe: "));
    Serial.print(value);
    Serial.print(F("  longest LED gap, ms: "));
    Serial.println(longestGap);
  }
}

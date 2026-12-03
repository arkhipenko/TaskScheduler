/*
   TaskScheduler tutorial 7, sketch 1 of 2: loops that wait

   Job: every 2 seconds start three sensors and wait until all three
   have a result. Then print the results. A heartbeat LED changes state
   every 50 ms at the same time.

   The three sensors are simulated in the sketch, so that you need no
   parts. They are ready after 120 ms, 250 ms and 400 ms. In each third
   cycle sensor 2 gives no answer.

   This sketch shows the problem: the loops that wait stop the LED. In
   the third cycle the sketch waits for sensor 2 and never comes back.

   Board:   Arduino Uno or compatible
   Wiring:  none
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-07-Wait-for-three-sensors-with-a-timeout
*/

const uint8_t LED_PIN = LED_BUILTIN;
const uint8_t SENSORS = 3;

const unsigned long HEARTBEAT_MS = 50;
const unsigned long CYCLE_MS     = 2000;

// ---- Simulated sensors ----
const unsigned long READY_AFTER_MS[SENSORS] = { 120, 250, 400 };
unsigned int  cycle     = 0;
unsigned long startedAt = 0;

void startSensors() {
  cycle++;
  startedAt = millis();
}

bool sensorReady(uint8_t i) {
  if (i == 1 && cycle % 3 == 0) return false;   // sensor 2 gives no answer
  return (millis() - startedAt >= READY_AFTER_MS[i]);
}

int sensorRead(uint8_t i) {
  return 100 * (i + 1) + cycle;
}
// ---- End of the simulated sensors ----

int           value[SENSORS];
unsigned long lastBeat   = 0;
unsigned long lastCycle  = 0;
unsigned long lastChange = 0;          // time of the last LED change
unsigned long longestGap = 0;          // longest time between two LED changes
bool          ledOn      = false;

// Job 2: start the sensors, wait for each of them, print the results
void readAll() {
  startSensors();
  for (uint8_t i = 0; i < SENSORS; i++) {
    while (!sensorReady(i)) { }        // wait for this sensor
    value[i] = sensorRead(i);
  }
  Serial.print(F("cycle "));
  Serial.print(cycle);
  Serial.print(F(": results"));
  for (uint8_t i = 0; i < SENSORS; i++) {
    Serial.print(F(" "));
    Serial.print(value[i]);
  }
  Serial.print(F("  longest LED gap, ms: "));
  Serial.println(longestGap);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  lastChange = millis();
}

void loop() {
  unsigned long now = millis();

  // Job 1: heartbeat LED
  if (now - lastBeat >= HEARTBEAT_MS) {
    lastBeat = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    if (now - lastChange > longestGap) longestGap = now - lastChange;
    lastChange = now;
  }

  // Job 2: the sensors
  if (now - lastCycle >= CYCLE_MS) {
    lastCycle = now;
    readAll();
  }
}

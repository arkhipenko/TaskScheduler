/*
   TaskScheduler tutorial 5, sketch 2 of 2: request, wait, read

   Job: read a soil moisture probe every 2 seconds. The probe gets power
   from a pin only for the reading, and needs 100 ms to settle.
   A heartbeat LED changes state every 50 ms at the same time.

   The reading is cut in two steps. One task turns the power on and
   starts a second task with a delay of 100 ms. The second task reads
   the probe. The scheduler runs the other tasks during the 100 ms.
   The sketch prints the longest time between two LED changes.

   Board:   Arduino Uno or compatible
   Wiring:  probe power to pin 7, probe output to A0 (the sketch also runs
            with nothing connected: the reading is then a random value)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-05-Read-a-slow-sensor-without-delay
*/

#include <TaskScheduler.h>

const uint8_t LED_PIN         = LED_BUILTIN;
const uint8_t PROBE_POWER_PIN = 7;
const uint8_t PROBE_PIN       = A0;

const unsigned long HEARTBEAT_MS    = 50;
const unsigned long PROBE_PERIOD_MS = 2000;
const unsigned long PROBE_SETTLE_MS = 100;

// Callback prototypes
void heartbeatCallback();
void probeStartCallback();
void probeReadCallback();

Scheduler ts;

Task tHeartbeat (HEARTBEAT_MS * TASK_MILLISECOND,    TASK_FOREVER, &heartbeatCallback,  &ts, true);
Task tProbeStart(PROBE_PERIOD_MS * TASK_MILLISECOND, TASK_FOREVER, &probeStartCallback, &ts, true);
Task tProbeRead (TASK_IMMEDIATE,                     TASK_ONCE,    &probeReadCallback,  &ts, false);

unsigned long lastChange = 0;          // time of the last LED change
unsigned long longestGap = 0;          // longest time between two LED changes
bool          ledOn      = false;

// Job 1: heartbeat LED. Runs every 50 ms
void heartbeatCallback() {
  unsigned long now = millis();
  ledOn = !ledOn;
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  if (now - lastChange > longestGap) longestGap = now - lastChange;
  lastChange = now;
}

// Job 2, step 1: turn the probe on and return. Runs every 2 seconds
void probeStartCallback() {
  digitalWrite(PROBE_POWER_PIN, HIGH);
  tProbeRead.restartDelayed(PROBE_SETTLE_MS * TASK_MILLISECOND);
}

// Job 2, step 2: read the probe. Runs once, 100 ms after step 1
void probeReadCallback() {
  int value = analogRead(PROBE_PIN);
  digitalWrite(PROBE_POWER_PIN, LOW);
  Serial.print(F("probe: "));
  Serial.print(value);
  Serial.print(F("  longest LED gap, ms: "));
  Serial.println(longestGap);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PROBE_POWER_PIN, OUTPUT);
  lastChange = millis();
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

/*
   TaskScheduler tutorial 7, sketch 2 of 2: a status request with a timeout

   Job: every 2 seconds start three sensors and wait until all three
   have a result. Then print the results. A heartbeat LED changes state
   every 50 ms at the same time.

   The three sensors are simulated in the sketch, so that you need no
   parts. They are ready after 120 ms, 250 ms and 400 ms. In each third
   cycle sensor 2 gives no answer.

   A StatusRequest object counts the three results. The task that prints
   the results waits for it. The status request has a timeout of
   1 second: if a sensor gives no answer, the task runs after 1 second
   and reports which sensor is missing.

   Board:   Arduino Uno or compatible
   Wiring:  none
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-07-Wait-for-three-sensors-with-a-timeout
*/

#define _TASK_STATUS_REQUEST           // StatusRequest objects
#define _TASK_TIMEOUT                  // timeout for tasks and status requests
#include <TaskScheduler.h>

const uint8_t LED_PIN = LED_BUILTIN;
const uint8_t SENSORS = 3;

const unsigned long HEARTBEAT_MS = 50;
const unsigned long CYCLE_MS     = 2000;
const unsigned long POLL_MS      = 10;
const unsigned long TIMEOUT_MS   = 1000;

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

// Callback prototypes
void heartbeatCallback();
void cycleCallback();
void pollCallback();
void resultCallback();

Scheduler     ts;
StatusRequest allReady;                // counts the results of the three sensors

Task tHeartbeat(HEARTBEAT_MS * TASK_MILLISECOND, TASK_FOREVER, &heartbeatCallback, &ts, true);
Task tCycle    (CYCLE_MS * TASK_MILLISECOND,     TASK_FOREVER, &cycleCallback,     &ts, true);
Task tPoll     (POLL_MS * TASK_MILLISECOND,      TASK_FOREVER, &pollCallback,      &ts, false);
Task tResult   (&resultCallback, &ts);           // has no interval: it waits for a status request

int           value[SENSORS];
bool          done[SENSORS];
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

// Job 2, step 1: start the sensors and return. Runs every 2 seconds
void cycleCallback() {
  startSensors();
  for (uint8_t i = 0; i < SENSORS; i++) done[i] = false;
  allReady.setWaiting(SENSORS);        // three results must come. The timeout starts here
  tResult.waitFor(&allReady);          // run tResult when the status request is complete
  tPoll.enable();
}

// Job 2, step 2: look at the sensors. Runs every 10 ms while results are missing
void pollCallback() {
  for (uint8_t i = 0; i < SENSORS; i++) {
    if (!done[i] && sensorReady(i)) {
      value[i] = sensorRead(i);
      done[i] = true;
      allReady.signal();               // one result came
    }
  }
}

// Job 2, step 3: print. Runs one time: after the third result, or after the timeout
void resultCallback() {
  tPoll.disable();
  Serial.print(F("cycle "));
  Serial.print(cycle);
  if (allReady.getStatus() == TASK_SR_TIMEOUT) {
    Serial.print(F(": timeout, no answer from sensor"));
    for (uint8_t i = 0; i < SENSORS; i++) {
      if (!done[i]) {
        Serial.print(F(" "));
        Serial.print(i + 1);
      }
    }
  }
  else {
    Serial.print(F(": results"));
    for (uint8_t i = 0; i < SENSORS; i++) {
      Serial.print(F(" "));
      Serial.print(value[i]);
    }
  }
  Serial.print(F("  longest LED gap, ms: "));
  Serial.println(longestGap);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  allReady.setTimeout(TIMEOUT_MS * TASK_MILLISECOND);
  lastChange = millis();
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

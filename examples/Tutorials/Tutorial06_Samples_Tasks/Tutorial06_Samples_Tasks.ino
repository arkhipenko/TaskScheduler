/*
   TaskScheduler tutorial 6, sketch 2 of 2: the scheduler counts the loop

   Job: every 2 seconds read an analog input 1000 times and print the
   average. A heartbeat LED changes state every 50 ms at the same time.

   The for loop becomes a task with 1000 runs. Each run does one reading
   and returns. The scheduler runs the other tasks between two readings.
   The sketch prints the longest time between two LED changes.

   Board:   Arduino Uno or compatible
   Wiring:  a signal on A0 (the sketch also runs with nothing connected:
            the average is then a random value)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-06-Process-many-items-without-a-long-loop
*/

#include <TaskScheduler.h>

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t SIGNAL_PIN = A0;

const unsigned long HEARTBEAT_MS = 50;
const unsigned long BATCH_MS     = 2000;
const unsigned int  SAMPLES      = 1000;

// Callback prototypes
void heartbeatCallback();
void batchCallback();
void sampleCallback();
bool sampleOnEnable();
void sampleOnDisable();

Scheduler ts;

Task tHeartbeat(HEARTBEAT_MS * TASK_MILLISECOND, TASK_FOREVER, &heartbeatCallback, &ts, true);
Task tBatch    (BATCH_MS * TASK_MILLISECOND,     TASK_FOREVER, &batchCallback,     &ts, true);
// The loop: 1000 runs with no wait between them. Created disabled
Task tSample   (TASK_IMMEDIATE,                  SAMPLES,      &sampleCallback,    &ts, false, &sampleOnEnable, &sampleOnDisable);

unsigned long sum        = 0;
unsigned long batchStart = 0;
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

// Job 2: start the readings. Runs every 2 seconds
void batchCallback() {
  tSample.restart();
}

// Before the loop: runs one time when tSample is enabled
bool sampleOnEnable() {
  sum = 0;
  batchStart = millis();
  return true;
}

// The body of the loop: one reading for each run
void sampleCallback() {
  sum += analogRead(SIGNAL_PIN);
}

// After the loop: runs one time when the 1000 runs are done
void sampleOnDisable() {
  Serial.print(F("average: "));
  Serial.print(sum / SAMPLES);
  Serial.print(F("  time for all readings, ms: "));
  Serial.print(millis() - batchStart);
  Serial.print(F("  longest LED gap, ms: "));
  Serial.println(longestGap);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  lastChange = millis();
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

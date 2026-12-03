/*
   TaskScheduler tutorial 11, sketch 2 of 2: two tasks, one counter, no lock

   Job: two jobs add 1 to the same counter, 200000 times each.
   The correct result is 400000.

   Each job is a TaskScheduler task. The two tasks run in one thread,
   one callback at a time, so no callback can run in the middle of
   another one. The counter needs no mutex.
   A callback must return quickly, so each run adds 1000 and returns.

   Board:   ESP32 (the sketch has no ESP32-specific code)
   Wiring:  none
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-11-Share-data-without-locks-on-ESP32
*/

#include <TaskScheduler.h>

const unsigned long COUNT_TO = 200000; // additions for each task
const unsigned long BATCH    = 1000;   // additions in one callback run

// Shared by the two tasks. volatile is not necessary here: it is kept
// so that the addition is the same code as in sketch 1
volatile unsigned long counter = 0;

// Callback prototypes
void countCallback();
void reportCallback();

Scheduler ts;

// Both counting tasks use the same callback
Task tCountA(TASK_IMMEDIATE, COUNT_TO / BATCH, &countCallback, &ts, true);
Task tCountB(TASK_IMMEDIATE, COUNT_TO / BATCH, &countCallback, &ts, true);
Task tReport(100 * TASK_MILLISECOND, TASK_FOREVER, &reportCallback, &ts, true);

// One run: add 1000 and return, so that the other tasks can run
void countCallback() {
  for (unsigned long i = 0; i < BATCH; i++) {
    counter = counter + 1;
  }
}

// When both counting tasks are complete: print the result and start again
void reportCallback() {
  if (tCountA.isEnabled() || tCountB.isEnabled()) return;

  Serial.print(F("expected: "));
  Serial.print(2 * COUNT_TO);
  Serial.print(F("  counted: "));
  Serial.println(counter);

  counter = 0;
  tCountA.restartDelayed(2 * TASK_SECOND);
  tCountB.restartDelayed(2 * TASK_SECOND);
}

void setup() {
  Serial.begin(115200);
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

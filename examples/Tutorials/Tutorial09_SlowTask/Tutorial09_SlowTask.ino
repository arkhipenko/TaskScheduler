/*
   TaskScheduler tutorial 9: find the slow task

   Job: three tasks. A fast LED task (every 10 ms), a measurement task
   (every 100 ms) and a display task. One of them is slow and makes the
   others late. Find it with numbers, not with a guess.

   The sketch is compiled with _TASK_TIMECRITICAL. For each run of a task
   the library then knows how late the run started. The sketch also
   measures how long each callback runs. A report task prints one short
   line each second, for one task at a time.

   Set SPLIT_DISPLAY to 1 to see the result after the correction: the
   display work is then done in six short runs.

   Board:   Arduino Uno or compatible
   Wiring:  none
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-09-Find-the-slow-task
*/

#define _TASK_TIMECRITICAL             // start delay and overrun data for each task
#include <TaskScheduler.h>

#define SPLIT_DISPLAY 0                // 0: one long run. 1: six short runs

const uint8_t LED_PIN = LED_BUILTIN;

const unsigned long BLINK_MS      = 10;
const unsigned long MEASURE_MS    = 100;
const unsigned long DISPLAY_MS    = 600;
const unsigned long REPORT_MS     = 1000;
const uint8_t       DISPLAY_PARTS = 6;
const unsigned long PART_MS       = 5;

// Callback prototypes
void blinkCallback();
void measureCallback();
void displayCallback();
void reportCallback();

Scheduler ts;

Task tBlink  (BLINK_MS * TASK_MILLISECOND,   TASK_FOREVER, &blinkCallback,   &ts, true);
Task tMeasure(MEASURE_MS * TASK_MILLISECOND, TASK_FOREVER, &measureCallback, &ts, true);
#if SPLIT_DISPLAY
Task tDisplay(DISPLAY_MS / DISPLAY_PARTS * TASK_MILLISECOND, TASK_FOREVER, &displayCallback, &ts, true);
#else
Task tDisplay(DISPLAY_MS * TASK_MILLISECOND, TASK_FOREVER, &displayCallback, &ts, true);
#endif
Task tReport (REPORT_MS * TASK_MILLISECOND,  TASK_FOREVER, &reportCallback,  &ts, true);

// ---- Data for the report: one set for each task ----
const uint8_t TASKS = 3;
const char* const NAME[TASKS] = { "blink", "measure", "display" };

long          worstDelay[TASKS];       // longest start delay, ms
unsigned int  lateRuns[TASKS];         // runs that started after the next run was due
unsigned long longestRun[TASKS];       // longest callback time, microseconds
unsigned long busyTime[TASKS];         // sum of the callback times, microseconds

// Call at the start of a callback
unsigned long noteStart(uint8_t i) {
  Task& t = ts.currentTask();
  if (t.getStartDelay() > worstDelay[i]) worstDelay[i] = t.getStartDelay();
  if (t.getOverrun() < 0) lateRuns[i]++;
  return micros();
}

// Call at the end of a callback
void noteEnd(uint8_t i, unsigned long startMicros) {
  unsigned long us = micros() - startMicros;
  if (us > longestRun[i]) longestRun[i] = us;
  busyTime[i] += us;
}
// ---- End of the data for the report ----

bool ledOn   = false;
long reading = 0;

// Stands for a slow library call, for example one part of a display update
void drawPart() {
  delay(PART_MS);
}

// Task 1: change the LED state. Runs every 10 ms
void blinkCallback() {
  unsigned long t0 = noteStart(0);
  ledOn = !ledOn;
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  noteEnd(0, t0);
}

// Task 2: a short measurement. Runs every 100 ms
void measureCallback() {
  unsigned long t0 = noteStart(1);
  reading = analogRead(A0);
  noteEnd(1, t0);
}

// Task 3: the display
void displayCallback() {
  unsigned long t0 = noteStart(2);
#if SPLIT_DISPLAY
  drawPart();                          // one part for each run, every 100 ms
#else
  for (uint8_t i = 0; i < DISPLAY_PARTS; i++) drawPart();   // all parts in one run, every 600 ms
#endif
  noteEnd(2, t0);
}

// The report: one short line each second, so that the report does not hold the other tasks.
// Each task has its line one time in 3 seconds
void reportCallback() {
  uint8_t i = (tReport.getRunCounter() - 1) % TASKS;
  Serial.print(NAME[i]);
  Serial.print(F(": delay "));
  Serial.print(worstDelay[i]);
  Serial.print(F(" ms, late "));
  Serial.print(lateRuns[i]);
  Serial.print(F(", run "));
  Serial.print(longestRun[i]);
  Serial.print(F(" us, share "));
  Serial.print(busyTime[i] / (TASKS * REPORT_MS * 10));   // percent of the last 3 seconds
  Serial.println(F(" %"));
  worstDelay[i] = 0;
  lateRuns[i]   = 0;
  longestRun[i] = 0;
  busyTime[i]   = 0;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

/*
   TaskScheduler quick start: two jobs, each with its own period

   Job: the built-in LED changes state every 500 ms. A line is printed
   every 2 seconds.

   This is the sketch of the quick start on the Home page of the wiki.

   Board:   Arduino Uno or compatible
   Wiring:  none
   Article: https://github.com/arkhipenko/TaskScheduler/wiki
*/

#include <TaskScheduler.h>

// Callback prototypes
void blinkCallback();
void printCallback();

Scheduler ts;

// A task: interval, number of runs, callback, scheduler, enabled
Task tBlink(500 * TASK_MILLISECOND, TASK_FOREVER, &blinkCallback, &ts, true);
Task tPrint(2 * TASK_SECOND,        TASK_FOREVER, &printCallback, &ts, true);

bool ledOn = false;

void blinkCallback() {
  ledOn = !ledOn;
  digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
}

void printCallback() {
  Serial.print(F("seconds since start: "));
  Serial.println(millis() / 1000);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();                        // the scheduler runs the tasks that are due
}

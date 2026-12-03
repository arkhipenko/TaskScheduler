/*
   TaskScheduler tutorial 10, sketch 2 of 2: sleep when no task is due

   Job: one time each second read a sensor and flash an LED for 20 ms.
   The device runs from a battery.

   The sketch is compiled with _TASK_SLEEP_ON_IDLE_RUN. After a pass in
   which no task ran, the scheduler puts the processor into idle sleep.
   On an AVR board the timer interrupt wakes it about 1 ms later.
   The sketch prints how many times loop() ran in the last second, and
   the part of the time the processor was in sleep.

   Board:   Arduino Uno or compatible (the built-in sleep method of the
            library is for AVR boards; see the article for other boards)
   Wiring:  a signal on A0 (the sketch also runs with nothing connected)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-10-Save-power-on-a-battery-device
*/

#define _TASK_SLEEP_ON_IDLE_RUN        // sleep after a pass with no work
#define _TASK_TIMECRITICAL             // only for the sleep time in the printed line
#include <TaskScheduler.h>

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t SIGNAL_PIN = A0;

const unsigned long READ_MS  = 1000;
const unsigned long FLASH_MS = 20;

// Callback prototypes
void readCallback();
void ledOffCallback();

Scheduler ts;

Task tRead  (READ_MS * TASK_MILLISECOND, TASK_FOREVER, &readCallback,   &ts, true);
Task tLedOff(TASK_IMMEDIATE,             TASK_ONCE,    &ledOffCallback, &ts, false);

unsigned long passes = 0;              // number of loop() runs in this second

// Job 1: read the sensor and start the flash. Runs one time each second
void readCallback() {
  int value = analogRead(SIGNAL_PIN);
  digitalWrite(LED_PIN, HIGH);
  tLedOff.restartDelayed(FLASH_MS * TASK_MILLISECOND);

  // Time in sleep against all the time since the last reset, both in microseconds
  unsigned long total = ts.getCpuLoadTotal();
  unsigned long sleep = ts.getCpuLoadIdle();

  Serial.print(F("value: "));
  Serial.print(value);
  Serial.print(F("  loop passes in the last second: "));
  Serial.print(passes);
  Serial.print(F("  time in sleep, percent: "));
  Serial.println(total >= 100 ? sleep / (total / 100) : 0);
  passes = 0;
  ts.cpuLoadReset();
}

// Job 2: end the flash. Runs one time, 20 ms after job 1
void ledOffCallback() {
  digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  ts.startNow();                       // task timing starts here, at the end of setup()
  ts.cpuLoadReset();
}

void loop() {
  ts.execute();
  passes++;
}

/*
   TaskScheduler tutorial 11, sketch 1 of 2: two FreeRTOS tasks, one counter

   Job: two jobs add 1 to the same counter, 200000 times each.
   The correct result is 400000.

   This sketch shows the problem. It does NOT use TaskScheduler.
   Each job is a FreeRTOS task on its own core. With USE_MUTEX 0 the
   counter has no protection and updates can be lost. With USE_MUTEX 1
   a mutex protects the counter.

   Board:   ESP32 with two cores (for example ESP32 DevKit)
   Wiring:  none
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-11-Share-data-without-locks-on-ESP32
*/

#include <Arduino.h>

#define USE_MUTEX 0                    // 0: no protection, 1: mutex

const unsigned long COUNT_TO = 200000; // additions for each task

volatile unsigned long counter = 0;    // shared by the two tasks
volatile bool doneA = false;           // each flag is written by one task only
volatile bool doneB = false;
SemaphoreHandle_t counterMutex;

// The same function runs as two tasks
void countTask(void* param) {
  volatile bool* done = (volatile bool*) param;

  for (unsigned long i = 0; i < COUNT_TO; i++) {
#if USE_MUTEX
    xSemaphoreTake(counterMutex, portMAX_DELAY);
    counter = counter + 1;
    xSemaphoreGive(counterMutex);
#else
    counter = counter + 1;             // read, add, write: the other task can run in between
#endif
    if (i % 10000 == 0) vTaskDelay(1); // let the idle task run
  }

  *done = true;
  vTaskDelete(NULL);
}

// Start one round: two tasks, one on each core
void startRound() {
  counter = 0;
  doneA = false;
  doneB = false;
  xTaskCreatePinnedToCore(countTask, "countA", 4096, (void*) &doneA, 1, NULL, 0);
  xTaskCreatePinnedToCore(countTask, "countB", 4096, (void*) &doneB, 1, NULL, 1);
}

void setup() {
  Serial.begin(115200);
  counterMutex = xSemaphoreCreateMutex();
  startRound();
}

void loop() {
  if (doneA && doneB) {
    Serial.print(F("expected: "));
    Serial.print(2 * COUNT_TO);
    Serial.print(F("  counted: "));
    Serial.println(counter);
    delay(2000);
    startRound();
  }
  delay(10);
}

/*
   TaskScheduler tutorial 12: the request queue for other threads (ESP32)

   With _TASK_THREAD_SAFE the library needs two functions from you:
   one puts a request into a queue, one takes a request out of it.
   The scheduler takes the requests out in its own thread.

   These functions must be in a source file of their own, not in the
   sketch file that includes TaskScheduler.h.
*/

#include "TsOptions.h"

#if defined(ARDUINO_ARCH_ESP32)

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <TaskSchedulerDeclarations.h>

#define TS_QUEUE_LEN        8          // number of requests the queue can hold
#define TS_ENQUEUE_WAIT_MS  10         // longest wait when the queue is full

static QueueHandle_t tsQueue = NULL;

// Call one time in setup(), before another thread sends a request
void initRequestQueue() {
  tsQueue = xQueueCreate(TS_QUEUE_LEN, sizeof(_task_request_t));
}

// Called by requestAction(), in the thread or interrupt handler that sends the request
bool _task_enqueue_request(_task_request_t* req) {
  if (tsQueue == NULL) return false;
  if (xPortInIsrContext()) {
    BaseType_t woken = pdFALSE;
    BaseType_t rc = xQueueSendFromISR(tsQueue, req, &woken);
    if (woken) portYIELD_FROM_ISR();
    return (rc == pdTRUE);
  }
  return (xQueueSend(tsQueue, req, pdMS_TO_TICKS(TS_ENQUEUE_WAIT_MS)) == pdTRUE);
}

// Called by the scheduler in execute(). It must not wait
bool _task_dequeue_request(_task_request_t* req) {
  if (tsQueue == NULL) return false;
  return (xQueueReceive(tsQueue, req, 0) == pdTRUE);
}

#endif

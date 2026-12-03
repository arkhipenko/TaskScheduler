/*
   TaskScheduler tutorial 12: compile options of the library

   Each source file that includes a TaskScheduler header must see the
   same options. Put them in one header and include it first.
*/

#ifndef TS_OPTIONS_H
#define TS_OPTIONS_H

#define _TASK_STATUS_REQUEST           // a task can wait for the end of another task

#if defined(ARDUINO_ARCH_AVR)
#define _TASK_SLEEP_ON_IDLE_RUN        // idle sleep after a pass with no work
#endif

#if defined(ARDUINO_ARCH_ESP32)
#define _TASK_THREAD_SAFE              // requests from other threads go through a queue
#endif

#endif

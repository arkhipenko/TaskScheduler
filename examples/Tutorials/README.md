# TaskScheduler tutorial sketches

These sketches belong to the tutorials in the wiki:
https://github.com/arkhipenko/TaskScheduler/wiki/Tutorials

Each tutorial has one or more sketches that show the usual solution, and one
sketch that does the same job with TaskScheduler.

| Tutorial | Sketch | What it is | Board |
|----------|--------|------------|-------|
| 2 | `Tutorial02_Button_Delay` | `delay()`: loses button presses | Arduino Uno |
| 2 | `Tutorial02_Button_Millis` | `millis()`: works, more code in `loop()` | Arduino Uno |
| 2 | `Tutorial02_Button_Tasks` | TaskScheduler: one task for each job | Arduino Uno |
| 5 | `Tutorial05_Sensor_Blocking` | sensor function with a `delay()` inside | Arduino Uno |
| 5 | `Tutorial05_Sensor_Tasks` | TaskScheduler: request, wait, read | Arduino Uno |
| 8 | `Tutorial08_Interrupt_InHandler` | all the work in the interrupt handler | Arduino Uno |
| 8 | `Tutorial08_Interrupt_Tasks` | TaskScheduler: the handler stores, a task works | Arduino Uno |
| 11 | `Tutorial11_Shared_FreeRTOS` | two FreeRTOS tasks and one counter | ESP32 |
| 11 | `Tutorial11_Shared_Tasks` | TaskScheduler: two tasks, one counter, no lock | ESP32 |

The sketches named `Delay`, `Blocking`, `InHandler` and `FreeRTOS` show a
problem. Do not use them as a base for your own code.

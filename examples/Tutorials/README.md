# TaskScheduler tutorial sketches

These sketches belong to the tutorials in the wiki:
https://github.com/arkhipenko/TaskScheduler/wiki/Tutorials

Each tutorial has one or more sketches that show the usual solution, and one
sketch that does the same job with TaskScheduler.

| Tutorial | Sketch | What it is | Board |
|----------|--------|------------|-------|
| - | `Tutorial00_QuickStart` | TaskScheduler: the quick start of the wiki Home page | Arduino Uno |
| 1 | `Tutorial01_TwoLeds_Delay` | `delay()`: the two periods add up | Arduino Uno |
| 1 | `Tutorial01_TwoLeds_Tasks` | TaskScheduler: one task for each LED | Arduino Uno |
| 2 | `Tutorial02_Button_Delay` | `delay()`: loses button presses | Arduino Uno |
| 2 | `Tutorial02_Button_Millis` | `millis()`: works, more code in `loop()` | Arduino Uno |
| 2 | `Tutorial02_Button_Tasks` | TaskScheduler: one task for each job | Arduino Uno |
| 3 | `Tutorial03_Beep_Millis` | flags and counters in `loop()`: the buzzer can stay on | Arduino Uno |
| 3 | `Tutorial03_Beep_Tasks` | TaskScheduler: iterations, OnEnable, OnDisable | Arduino Uno |
| 4 | `Tutorial04_TrafficLight_Delay` | a chain of `delay()` calls: loses the button press | Arduino Uno |
| 4 | `Tutorial04_TrafficLight_Tasks` | TaskScheduler: one callback for each state | Arduino Uno |
| 5 | `Tutorial05_Sensor_Blocking` | sensor function with a `delay()` inside | Arduino Uno |
| 5 | `Tutorial05_Sensor_Tasks` | TaskScheduler: request, wait, read | Arduino Uno |
| 6 | `Tutorial06_Samples_Loop` | a long `for` loop: stops the other jobs | Arduino Uno |
| 6 | `Tutorial06_Samples_Tasks` | TaskScheduler: the scheduler counts the loop | Arduino Uno |
| 7 | `Tutorial07_Sensors_Polling` | loops that wait: never comes back when a sensor gives no answer | Arduino Uno |
| 7 | `Tutorial07_Sensors_Tasks` | TaskScheduler: a status request with a timeout | Arduino Uno |
| 8 | `Tutorial08_Interrupt_InHandler` | all the work in the interrupt handler | Arduino Uno |
| 8 | `Tutorial08_Interrupt_Tasks` | TaskScheduler: the handler stores, a task works | Arduino Uno |
| 9 | `Tutorial09_SlowTask` | TaskScheduler: find the task that makes the others late | Arduino Uno |
| 10 | `Tutorial10_Battery_Millis` | a loop that never rests | Arduino Uno |
| 10 | `Tutorial10_Battery_Tasks` | TaskScheduler: sleep when no task is due | Arduino Uno |
| 11 | `Tutorial11_Shared_FreeRTOS` | two FreeRTOS tasks and one counter | ESP32 |
| 11 | `Tutorial11_Shared_Tasks` | TaskScheduler: two tasks, one counter, no lock | ESP32 |
| 12 | `Tutorial12_Irrigation` | TaskScheduler: a complete irrigation controller | Arduino Uno, ESP32 |

The sketches named `Delay`, `Millis` (tutorials 3 and 10), `Loop`, `Polling`,
`Blocking`, `InHandler` and `FreeRTOS` show a problem. Do not use them as a
base for your own code.

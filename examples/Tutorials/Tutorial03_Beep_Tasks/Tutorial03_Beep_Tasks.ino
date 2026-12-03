/*
   TaskScheduler tutorial 3, sketch 2 of 2: iterations, OnEnable, OnDisable

   Job: a press of the button starts 3 beeps (300 ms on, 300 ms off).
   A second press during the beeps stops them. The buzzer must be off
   after the beeps end, however they end.

   The beeps are one task with 6 runs: on, off, on, off, on, off.
   The scheduler counts the runs. The OnDisable function turns the buzzer
   off. The scheduler calls it when the runs are done and also when
   the task is disabled by the second press.

   Board:   Arduino Uno or compatible
   Wiring:  active buzzer from pin 8 to GND, push button from pin 2 to GND
            (with no buzzer: set BUZZER_PIN to LED_BUILTIN)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-03-Beep-three-times-and-always-end-silent
*/

#include <TaskScheduler.h>

const uint8_t BUZZER_PIN = 8;
const uint8_t BUTTON_PIN = 2;

const uint8_t       BEEPS     = 3;
const unsigned long BEEP_MS   = 300;   // time on, and time off
const unsigned long BUTTON_MS = 20;

// Callback prototypes
void buttonCallback();
void beepCallback();
bool beepOnEnable();
void beepOnDisable();

Scheduler ts;

Task tButton(BUTTON_MS * TASK_MILLISECOND, TASK_FOREVER, &buttonCallback, &ts, true);
// The beeps: 6 runs, one every 300 ms. Created disabled. Last two parameters: OnEnable, OnDisable
Task tBeep  (BEEP_MS * TASK_MILLISECOND,   2 * BEEPS,    &beepCallback,   &ts, false, &beepOnEnable, &beepOnDisable);

bool wasPressed = false;

// Job 1: read the button. Runs every 20 ms
void buttonCallback() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed && !wasPressed) {
    if (tBeep.isEnabled()) tBeep.disable();   // stop
    else                   tBeep.restart();   // start with the first beep
  }
  wasPressed = pressed;
}

// Job 2: the beeps. Runs 1, 3 and 5 turn the buzzer on. Runs 2, 4 and 6 turn it off
void beepCallback() {
  bool on = (tBeep.getRunCounter() % 2 == 1);
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}

// Runs one time when the task is enabled
bool beepOnEnable() {
  Serial.println(F("beeps started"));
  return true;                         // true: the task can start
}

// Runs one time when the task is disabled: after the last run, or by disable()
void beepOnDisable() {
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println(F("beeps ended"));
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

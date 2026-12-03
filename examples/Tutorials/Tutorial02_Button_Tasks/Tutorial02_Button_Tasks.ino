/*
   TaskScheduler tutorial 2, sketch 3 of 3: one task for each job

   Job: blink the LED and count the presses of a button.

   Each job is a Task with its own interval. The scheduler does the
   time keeping. No press is lost if it is longer than 20 ms.

   Board:   Arduino Uno or compatible
   Wiring:  push button between pin 2 and GND. The LED is the on-board LED
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-02-Blink-an-LED-and-read-a-button
*/

#include <TaskScheduler.h>

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t BUTTON_PIN = 2;

// Callback prototypes
void blinkCallback();
void buttonCallback();

Scheduler ts;

// One task for each job: interval, number of runs, callback, scheduler, enabled
Task tBlink (500 * TASK_MILLISECOND, TASK_FOREVER, &blinkCallback,  &ts, true);
Task tButton( 20 * TASK_MILLISECOND, TASK_FOREVER, &buttonCallback, &ts, true);

unsigned int presses    = 0;
bool         wasPressed = false;
bool         ledOn      = false;

// Job 1: change the LED state. Runs every 500 ms
void blinkCallback() {
  ledOn = !ledOn;
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
}

// Job 2: read the button. Runs every 20 ms
void buttonCallback() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed && !wasPressed) {
    presses++;
    Serial.print(F("presses: "));
    Serial.println(presses);
  }
  wasPressed = pressed;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

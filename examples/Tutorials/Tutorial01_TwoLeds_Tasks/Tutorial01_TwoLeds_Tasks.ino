/*
   TaskScheduler tutorial 1, sketch 2 of 2: two tasks

   Job: LED A changes state every 500 ms. LED B changes state every 300 ms.

   Each LED has its own task with its own interval. The sketch prints the
   time between two changes of each LED.

   Board:   Arduino Uno or compatible
   Wiring:  LED A is the built-in LED. LED B with a resistor from pin 12 to GND
            (the sketch also runs with no LED B: read the printed times)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-01-Blink-two-LEDs-at-two-rates
*/

#include <TaskScheduler.h>

const uint8_t LED_A_PIN = LED_BUILTIN;
const uint8_t LED_B_PIN = 12;

const unsigned long LED_A_MS = 500;
const unsigned long LED_B_MS = 300;

// Callback prototypes
void changeA();
void changeB();

Scheduler ts;

// One task for each LED: interval, number of runs, callback, scheduler, enabled
Task tLedA(LED_A_MS * TASK_MILLISECOND, TASK_FOREVER, &changeA, &ts, true);
Task tLedB(LED_B_MS * TASK_MILLISECOND, TASK_FOREVER, &changeB, &ts, true);

bool          onA   = false;
bool          onB   = false;
unsigned long lastA = 0;               // time of the last change of LED A
unsigned long lastB = 0;               // time of the last change of LED B

// Job 1: change the state of LED A. Runs every 500 ms
void changeA() {
  unsigned long now = millis();
  onA = !onA;
  digitalWrite(LED_A_PIN, onA ? HIGH : LOW);
  Serial.print(F("LED A changed after, ms: "));
  Serial.println(now - lastA);
  lastA = now;
}

// Job 2: change the state of LED B. Runs every 300 ms
void changeB() {
  unsigned long now = millis();
  onB = !onB;
  digitalWrite(LED_B_PIN, onB ? HIGH : LOW);
  Serial.print(F("LED B changed after, ms: "));
  Serial.println(now - lastB);
  lastB = now;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_A_PIN, OUTPUT);
  pinMode(LED_B_PIN, OUTPUT);
  lastA = lastB = millis();
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

/*
   TaskScheduler tutorial 8, sketch 2 of 2: the handler stores, a task works

   Job: count the pulses on an interrupt pin. For each group of pulses,
   turn the LED on for 200 ms and print the count.

   The interrupt handler only counts the pulse and stores its time.
   A task reads these values every 5 ms and does the work.
   The sketch prints the time from the last pulse to the reaction.

   Board:   Arduino Uno or compatible
   Wiring:  push button (or a pulse source) between pin 2 and GND
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-08-React-to-an-interrupt
*/

#include <TaskScheduler.h>

const uint8_t LED_PIN   = LED_BUILTIN;
const uint8_t PULSE_PIN = 2;           // pin with an external interrupt

const unsigned long POLL_MS   = 5;
const unsigned long LED_ON_MS = 200;

// Callback prototypes
void pulseHandler();
void eventCallback();
void ledOffCallback();

Scheduler ts;

Task tEvent (POLL_MS * TASK_MILLISECOND, TASK_FOREVER, &eventCallback,  &ts, true);
Task tLedOff(TASK_IMMEDIATE,             TASK_ONCE,    &ledOffCallback, &ts, false);

// Shared with the interrupt handler. Tasks read them with interrupts off
volatile unsigned long isrPulses     = 0;   // pulses since the last read
volatile unsigned long isrLastMicros = 0;   // time of the last pulse

unsigned long pulses = 0;                   // total. Used by the tasks only

// Interrupt handler: store the facts and return
void pulseHandler() {
  isrPulses     = isrPulses + 1;
  isrLastMicros = micros();
}

// Runs every 5 ms: take the values from the handler and do the work
void eventCallback() {
  // A 4-byte value is not read in one step on an 8-bit board.
  // Interrupts are off for the copy, so the handler cannot change it half way
  noInterrupts();
  unsigned long newPulses  = isrPulses;
  unsigned long lastMicros = isrLastMicros;
  isrPulses = 0;
  interrupts();

  if (newPulses == 0) return;          // no pulse: nothing to do

  unsigned long reaction = micros() - lastMicros;
  pulses += newPulses;

  digitalWrite(LED_PIN, HIGH);
  tLedOff.restartDelayed(LED_ON_MS * TASK_MILLISECOND);

  Serial.print(F("pulses: "));
  Serial.print(pulses);
  Serial.print(F("  new: "));
  Serial.print(newPulses);
  Serial.print(F("  reaction, us: "));
  Serial.println(reaction);
}

// Runs once, 200 ms after the last group of pulses
void ledOffCallback() {
  digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PULSE_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PULSE_PIN), pulseHandler, FALLING);
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

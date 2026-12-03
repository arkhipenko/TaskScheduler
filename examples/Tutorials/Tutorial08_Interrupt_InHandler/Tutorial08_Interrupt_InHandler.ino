/*
   TaskScheduler tutorial 8, sketch 1 of 2: all the work in the interrupt handler

   Job: count the pulses on an interrupt pin. For each pulse, turn the
   LED on for 200 ms and print the count.

   This sketch shows the problem. It does NOT use TaskScheduler.
   The interrupt handler does all the work. delay() and millis() do not
   work as expected in an interrupt handler, and all other interrupts
   wait until the handler returns.

   Board:   Arduino Uno or compatible
   Wiring:  push button (or a pulse source) between pin 2 and GND
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-08-React-to-an-interrupt
*/

const uint8_t LED_PIN   = LED_BUILTIN;
const uint8_t PULSE_PIN = 2;           // pin with an external interrupt

volatile unsigned long pulses = 0;

// Interrupt handler: it does all the work. This is the problem
void pulseHandler() {
  pulses = pulses + 1;
  digitalWrite(LED_PIN, HIGH);
  Serial.print(F("pulses: "));
  Serial.print(pulses);
  Serial.print(F("  at ms: "));
  Serial.println(millis());            // millis() does not count in the handler
  delay(200);                          // delay() does not work in the handler
  digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PULSE_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PULSE_PIN), pulseHandler, FALLING);
}

void loop() {
}

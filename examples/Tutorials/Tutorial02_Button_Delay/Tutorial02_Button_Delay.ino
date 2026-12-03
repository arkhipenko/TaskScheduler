/*
   TaskScheduler tutorial 2, sketch 1 of 3: the delay() way

   Job: blink the LED and count the presses of a button.

   This sketch shows the problem. It does NOT use TaskScheduler.
   The button is read once per second, between the delay() calls,
   so a short press is lost.

   Board:   Arduino Uno or compatible
   Wiring:  push button between pin 2 and GND. The LED is the on-board LED
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-02-Blink-an-LED-and-read-a-button
*/

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t BUTTON_PIN = 2;

unsigned int presses    = 0;
bool         wasPressed = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);                          // nothing else can run here
  digitalWrite(LED_PIN, LOW);
  delay(500);                          // or here

  // The button is read only once per second
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed && !wasPressed) {
    presses++;
    Serial.print(F("presses: "));
    Serial.println(presses);
  }
  wasPressed = pressed;
}

/*
   TaskScheduler tutorial 2, sketch 2 of 3: the millis() way

   Job: blink the LED and count the presses of a button.

   This sketch works. It does NOT use TaskScheduler.
   Each job needs its own time stamp and its own "is it time?" test
   in loop(). The sketch is here to compare it with sketch 3.

   Board:   Arduino Uno or compatible
   Wiring:  push button between pin 2 and GND. The LED is the on-board LED
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-02-Blink-an-LED-and-read-a-button
*/

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t BUTTON_PIN = 2;

const unsigned long BLINK_MS  = 500;
const unsigned long BUTTON_MS = 20;

unsigned long lastBlink  = 0;          // one time stamp for each job
unsigned long lastButton = 0;

unsigned int presses    = 0;
bool         wasPressed = false;
bool         ledOn      = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
}

void loop() {
  unsigned long now = millis();

  // Job 1: change the LED state every 500 ms
  if (now - lastBlink >= BLINK_MS) {
    lastBlink = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }

  // Job 2: read the button every 20 ms
  if (now - lastButton >= BUTTON_MS) {
    lastButton = now;
    bool pressed = (digitalRead(BUTTON_PIN) == LOW);
    if (pressed && !wasPressed) {
      presses++;
      Serial.print(F("presses: "));
      Serial.println(presses);
    }
    wasPressed = pressed;
  }
}

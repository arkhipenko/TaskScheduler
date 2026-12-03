/*
   TaskScheduler tutorial 3, sketch 1 of 2: flags and counters in loop()

   Job: a press of the button starts 3 beeps (300 ms on, 300 ms off).
   A second press during the beeps stops them. The buzzer must be off
   after the beeps end, however they end.

   This sketch shows the problem: the state of the beeps is in four
   variables, and each path that ends the beeps must turn the buzzer off.
   The path for the second press does not do it. Press the button while
   the buzzer is on: the buzzer stays on.

   Board:   Arduino Uno or compatible
   Wiring:  active buzzer from pin 8 to GND, push button from pin 2 to GND
            (with no buzzer: set BUZZER_PIN to LED_BUILTIN)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-03-Beep-three-times-and-always-end-silent
*/

const uint8_t BUZZER_PIN = 8;
const uint8_t BUTTON_PIN = 2;

const uint8_t       BEEPS       = 3;
const unsigned long BEEP_MS     = 300;   // time on, and time off
const unsigned long BUTTON_MS   = 20;

// State of the beeps
bool          beeping    = false;
bool          buzzerOn   = false;
uint8_t       beepsLeft  = 0;
unsigned long lastChange = 0;

// State of the button
bool          wasPressed = false;
unsigned long lastSample = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
}

void loop() {
  unsigned long now = millis();

  // Job 1: read the button every 20 ms
  if (now - lastSample >= BUTTON_MS) {
    lastSample = now;
    bool pressed = (digitalRead(BUTTON_PIN) == LOW);
    if (pressed && !wasPressed) {
      if (beeping) {
        beeping = false;               // stop. The buzzer pin is not changed here
        Serial.println(F("beeps stopped"));
      }
      else {
        beeping = true;                // start with the first beep
        beepsLeft = BEEPS;
        buzzerOn = true;
        digitalWrite(BUZZER_PIN, HIGH);
        lastChange = now;
        Serial.println(F("beeps started"));
      }
    }
    wasPressed = pressed;
  }

  // Job 2: the beeps
  if (beeping && now - lastChange >= BEEP_MS) {
    lastChange = now;
    if (buzzerOn) {
      buzzerOn = false;
      digitalWrite(BUZZER_PIN, LOW);
      beepsLeft--;
      if (beepsLeft == 0) {
        beeping = false;
        Serial.println(F("beeps done"));
      }
    }
    else {
      buzzerOn = true;
      digitalWrite(BUZZER_PIN, HIGH);
    }
  }
}

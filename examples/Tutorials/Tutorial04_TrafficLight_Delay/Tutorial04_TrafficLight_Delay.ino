/*
   TaskScheduler tutorial 4, sketch 1 of 2: a chain of delay() calls

   Job: a traffic light. Green 5 s, yellow 2 s, red 5 s, and again.
   A press of the pedestrian button during green must end the green
   phase at once. A wait LED shows that the press was seen. It goes off
   when the red phase ends.

   This sketch shows the problem: the sketch reads the button only
   between two phases. A short press during a phase is lost.

   Board:   Arduino Uno or compatible
   Wiring:  red LED on pin 10, yellow LED on pin 9, green LED on pin 8
            (each with a resistor to GND), push button from pin 2 to GND.
            The wait LED is the built-in LED
            (the sketch also runs with the button only: read the printed lines)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-04-Run-a-traffic-light-as-a-state-machine
*/

const uint8_t RED_PIN      = 10;
const uint8_t YELLOW_PIN   = 9;
const uint8_t GREEN_PIN    = 8;
const uint8_t WAIT_LED_PIN = LED_BUILTIN;
const uint8_t BUTTON_PIN   = 2;

const unsigned long GREEN_MS  = 5000;
const unsigned long YELLOW_MS = 2000;
const unsigned long RED_MS    = 5000;

bool walkRequest = false;

void setLights(bool red, bool yellow, bool green) {
  digitalWrite(RED_PIN,    red    ? HIGH : LOW);
  digitalWrite(YELLOW_PIN, yellow ? HIGH : LOW);
  digitalWrite(GREEN_PIN,  green  ? HIGH : LOW);
}

void checkButton() {
  if (digitalRead(BUTTON_PIN) == LOW && !walkRequest) {
    walkRequest = true;
    digitalWrite(WAIT_LED_PIN, HIGH);
    Serial.print(millis());
    Serial.println(F(" ms: walk request"));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(WAIT_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
}

void loop() {
  setLights(false, false, true);
  Serial.print(millis());
  Serial.println(F(" ms: green"));
  checkButton();
  if (!walkRequest) delay(GREEN_MS);   // the button is not read during this time

  setLights(false, true, false);
  Serial.print(millis());
  Serial.println(F(" ms: yellow"));
  delay(YELLOW_MS);

  setLights(true, false, false);
  Serial.print(millis());
  Serial.println(F(" ms: red"));
  delay(RED_MS);

  walkRequest = false;
  digitalWrite(WAIT_LED_PIN, LOW);
}

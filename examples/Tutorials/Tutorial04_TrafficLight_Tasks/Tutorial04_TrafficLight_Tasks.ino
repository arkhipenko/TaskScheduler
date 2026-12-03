/*
   TaskScheduler tutorial 4, sketch 2 of 2: one callback for each state

   Job: a traffic light. Green 5 s, yellow 2 s, red 5 s, and again.
   A press of the pedestrian button during green must end the green
   phase at once. A wait LED shows that the press was seen. It goes off
   when the red phase ends.

   The light is one task. Each state is one callback. A callback shows
   its lights, names the callback of the next state, and tells the
   scheduler how long to wait. A second task reads the button.

   Board:   Arduino Uno or compatible
   Wiring:  red LED on pin 10, yellow LED on pin 9, green LED on pin 8
            (each with a resistor to GND), push button from pin 2 to GND.
            The wait LED is the built-in LED
            (the sketch also runs with the button only: read the printed lines)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-04-Run-a-traffic-light-as-a-state-machine
*/

#include <TaskScheduler.h>

const uint8_t RED_PIN      = 10;
const uint8_t YELLOW_PIN   = 9;
const uint8_t GREEN_PIN    = 8;
const uint8_t WAIT_LED_PIN = LED_BUILTIN;
const uint8_t BUTTON_PIN   = 2;

const unsigned long GREEN_MS  = 5000;
const unsigned long YELLOW_MS = 2000;
const unsigned long RED_MS    = 5000;
const unsigned long BUTTON_MS = 20;

// Callback prototypes
void greenCallback();
void yellowCallback();
void redCallback();
void endOfRedCallback();
void buttonCallback();

Scheduler ts;

// The light: starts in the green state. Each callback sets the time to the next run
Task tLight (TASK_IMMEDIATE,               TASK_FOREVER, &greenCallback,  &ts, true);
Task tButton(BUTTON_MS * TASK_MILLISECOND, TASK_FOREVER, &buttonCallback, &ts, true);

bool greenNow    = false;
bool walkRequest = false;
bool wasPressed  = false;

void setLights(bool red, bool yellow, bool green) {
  digitalWrite(RED_PIN,    red    ? HIGH : LOW);
  digitalWrite(YELLOW_PIN, yellow ? HIGH : LOW);
  digitalWrite(GREEN_PIN,  green  ? HIGH : LOW);
}

// State 1: green
void greenCallback() {
  setLights(false, false, true);
  greenNow = true;
  Serial.print(millis());
  Serial.println(F(" ms: green"));
  tLight.setCallback(&yellowCallback);          // the next state
  tLight.delay(GREEN_MS * TASK_MILLISECOND);    // the time in this state
}

// State 2: yellow
void yellowCallback() {
  setLights(false, true, false);
  greenNow = false;
  Serial.print(millis());
  Serial.println(F(" ms: yellow"));
  tLight.setCallback(&redCallback);
  tLight.delay(YELLOW_MS * TASK_MILLISECOND);
}

// State 3: red
void redCallback() {
  setLights(true, false, false);
  Serial.print(millis());
  Serial.println(F(" ms: red"));
  tLight.setCallback(&endOfRedCallback);
  tLight.delay(RED_MS * TASK_MILLISECOND);
}

// End of red: clear the walk request and go to green at once
void endOfRedCallback() {
  walkRequest = false;
  digitalWrite(WAIT_LED_PIN, LOW);
  tLight.setCallback(&greenCallback);
  tLight.forceNextIteration();
}

// The button. Runs every 20 ms, also during a light phase
void buttonCallback() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed && !wasPressed && !walkRequest) {
    walkRequest = true;
    digitalWrite(WAIT_LED_PIN, HIGH);
    Serial.print(millis());
    Serial.println(F(" ms: walk request"));
    if (greenNow) tLight.forceNextIteration();  // end the green phase now
  }
  wasPressed = pressed;
}

void setup() {
  Serial.begin(115200);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(WAIT_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

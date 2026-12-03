/*
   TaskScheduler tutorial 6, sketch 1 of 2: a long loop

   Job: every 2 seconds read an analog input 1000 times and print the
   average. A heartbeat LED changes state every 50 ms at the same time.

   This sketch shows the problem: the for loop holds the processor until
   all 1000 readings are done. The LED stops for that time. The sketch
   prints the longest time between two LED changes.

   Board:   Arduino Uno or compatible
   Wiring:  a signal on A0 (the sketch also runs with nothing connected:
            the average is then a random value)
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-06-Process-many-items-without-a-long-loop
*/

const uint8_t LED_PIN    = LED_BUILTIN;
const uint8_t SIGNAL_PIN = A0;

const unsigned long HEARTBEAT_MS = 50;
const unsigned long BATCH_MS     = 2000;
const unsigned int  SAMPLES      = 1000;

unsigned long lastBeat   = 0;
unsigned long lastBatch  = 0;
unsigned long lastChange = 0;          // time of the last LED change
unsigned long longestGap = 0;          // longest time between two LED changes
bool          ledOn      = false;

// Job 2: read the input 1000 times
void sampleAll() {
  unsigned long start = millis();
  unsigned long sum = 0;
  for (unsigned int i = 0; i < SAMPLES; i++) {
    sum += analogRead(SIGNAL_PIN);
  }
  Serial.print(F("average: "));
  Serial.print(sum / SAMPLES);
  Serial.print(F("  time for all readings, ms: "));
  Serial.print(millis() - start);
  Serial.print(F("  longest LED gap, ms: "));
  Serial.println(longestGap);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  lastChange = millis();
}

void loop() {
  unsigned long now = millis();

  // Job 1: heartbeat LED
  if (now - lastBeat >= HEARTBEAT_MS) {
    lastBeat = now;
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    if (now - lastChange > longestGap) longestGap = now - lastChange;
    lastChange = now;
  }

  // Job 2: the readings
  if (now - lastBatch >= BATCH_MS) {
    lastBatch = now;
    sampleAll();
  }
}

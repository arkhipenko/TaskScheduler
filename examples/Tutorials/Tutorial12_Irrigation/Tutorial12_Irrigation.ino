/*
   TaskScheduler tutorial 12: a complete irrigation controller

   Job: water a plant.
   - Read a soil probe every 10 seconds. The probe gets power only for
     the reading and needs 100 ms to settle.
   - If the soil is dry, run the pump for 5 seconds, then let the water
     soak in for 20 seconds before the next watering can start.
   - A press of the button starts a watering at once. A press during
     a watering stops it.
   - The pump must be off after a watering ends, however it ends.
   - A heartbeat LED changes state every 500 ms.
   - On an ESP32 a second thread also asks for a watering every 60 seconds.
     It stands for a network thread that receives a remote command.

   The sketch runs on an Arduino Uno and on an ESP32. The options of the
   library are in TsOptions.h. The request queue for the second thread is
   in RequestQueue.cpp (ESP32 only).

   Board:   Arduino Uno or compatible, or ESP32
   Wiring:  see the pin constants below. The sketch also runs with nothing
            connected: read the printed lines
   Article: https://github.com/arkhipenko/TaskScheduler/wiki/Tutorial-12-A-complete-irrigation-controller
*/

#include "TsOptions.h"                 // the compile options, the same for all files
#include <TaskScheduler.h>

#if defined(ARDUINO_ARCH_ESP32)
const uint8_t LED_PIN         = 2;      // the on-board LED of many ESP32 boards
const uint8_t PROBE_POWER_PIN = 25;
const uint8_t PROBE_PIN       = 34;
const uint8_t PUMP_PIN        = 26;
const uint8_t BUTTON_PIN      = 27;
#else
const uint8_t LED_PIN         = LED_BUILTIN;
const uint8_t PROBE_POWER_PIN = 7;
const uint8_t PROBE_PIN       = A0;
const uint8_t PUMP_PIN        = 8;
const uint8_t BUTTON_PIN      = 2;      // interrupt pin on an Uno
#endif

#ifndef IRAM_ATTR
#define IRAM_ATTR                      // an ESP32 needs it for interrupt handlers. Other boards do not
#endif

const int DRY_LIMIT = 400;             // a reading below this value means dry soil. Set it for your probe

const unsigned long HEARTBEAT_MS    = 500;
const unsigned long PROBE_PERIOD_MS = 10000;
const unsigned long PROBE_SETTLE_MS = 100;
const unsigned long PUMP_MS         = 5000;
const unsigned long SOAK_MS         = 20000;
const unsigned long BUTTON_POLL_MS  = 20;
const unsigned long BUTTON_LOCK_MS  = 300;  // ignore contact bounce for this time after a press
const unsigned long REMOTE_MS       = 60000;

// Callback prototypes
void heartbeatCallback();
void probeStartCallback();
void probeReadCallback();
void pumpOnCallback();
void soakCallback();
void waterDoneCallback();
void waterOnDisable();
void IRAM_ATTR buttonHandler();        // interrupt handler: on an ESP32 it must be in RAM
void buttonCallback();
void summaryCallback();
void remoteCallback();

Scheduler ts;

Task tHeartbeat (HEARTBEAT_MS * TASK_MILLISECOND,    TASK_FOREVER, &heartbeatCallback,  &ts, true);
Task tProbeStart(PROBE_PERIOD_MS * TASK_MILLISECOND, TASK_FOREVER, &probeStartCallback, &ts, true);
Task tProbeRead (TASK_IMMEDIATE,                     TASK_ONCE,    &probeReadCallback,  &ts, false);
// One watering: pump on, soak, done. OnDisable turns the pump off
Task tWater     (TASK_IMMEDIATE,                     TASK_FOREVER, &pumpOnCallback,     &ts, false, NULL, &waterOnDisable);
Task tButton    (BUTTON_POLL_MS * TASK_MILLISECOND,  TASK_FOREVER, &buttonCallback,     &ts, true);
Task tSummary   (&summaryCallback, &ts);             // waits for the end of a watering
#if defined(ARDUINO_ARCH_ESP32)
Task tRemote    (TASK_IMMEDIATE,                     TASK_ONCE,    &remoteCallback,     &ts, false);
#endif

volatile bool buttonFlag = false;      // set in the interrupt handler, read in tButton
unsigned long lastPress  = 0;
bool          ledOn      = false;
int           soil       = 0;
unsigned int  waterings  = 0;

// Start one watering, if none is in progress. Call only from a task callback
void startWatering() {
  if (tWater.isEnabled()) return;
  tWater.setCallback(&pumpOnCallback);
  tWater.restart();
  tSummary.waitFor(tWater.getInternalStatusRequest());   // run tSummary when tWater ends
}

// Heartbeat LED. Runs every 500 ms
void heartbeatCallback() {
  ledOn = !ledOn;
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
}

// Probe, step 1: turn the probe on and return. Runs every 10 seconds
void probeStartCallback() {
  digitalWrite(PROBE_POWER_PIN, HIGH);
  tProbeRead.restartDelayed(PROBE_SETTLE_MS * TASK_MILLISECOND);
}

// Probe, step 2: read the probe. Runs one time, 100 ms after step 1
void probeReadCallback() {
  soil = analogRead(PROBE_PIN);
  digitalWrite(PROBE_POWER_PIN, LOW);
  Serial.print(millis());
  Serial.print(F(" ms: soil "));
  Serial.println(soil);
  if (soil < DRY_LIMIT) startWatering();
}

// Watering, state 1: pump on for 5 seconds
void pumpOnCallback() {
  digitalWrite(PUMP_PIN, HIGH);
  Serial.print(millis());
  Serial.println(F(" ms: pump on"));
  tWater.setCallback(&soakCallback);
  tWater.delay(PUMP_MS * TASK_MILLISECOND);
}

// Watering, state 2: pump off, let the water soak in for 20 seconds
void soakCallback() {
  digitalWrite(PUMP_PIN, LOW);
  Serial.print(millis());
  Serial.println(F(" ms: pump off, soak"));
  tWater.setCallback(&waterDoneCallback);
  tWater.delay(SOAK_MS * TASK_MILLISECOND);
}

// Watering, state 3: done
void waterDoneCallback() {
  tWater.disable();
}

// Runs each time tWater is disabled, from any state
void waterOnDisable() {
  digitalWrite(PUMP_PIN, LOW);
}

// The interrupt handler only sets a flag
void buttonHandler() {
  buttonFlag = true;
}

// The button. Runs every 20 ms and reads the flag
void buttonCallback() {
  if (!buttonFlag) return;
  buttonFlag = false;
  if (millis() - lastPress < BUTTON_LOCK_MS) return;   // contact bounce
  lastPress = millis();
  Serial.print(millis());
  Serial.println(F(" ms: button"));
  if (tWater.isEnabled()) tWater.disable();            // stop: OnDisable turns the pump off
  else                    startWatering();
}

// Runs one time after each watering, however it ended
void summaryCallback() {
  waterings++;
  Serial.print(millis());
  Serial.print(F(" ms: watering "));
  Serial.print(waterings);
  Serial.println(F(" ended"));
}

#if defined(ARDUINO_ARCH_ESP32)
void initRequestQueue();               // in RequestQueue.cpp

// Runs in the scheduler thread when the second thread asked for a watering
void remoteCallback() {
  Serial.print(millis());
  Serial.println(F(" ms: remote command"));
  startWatering();
}

// The second thread. It must not call Task methods. It sends a request to the scheduler
void remoteThread(void* parameter) {
  (void) parameter;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(REMOTE_MS));
    ts.requestAction(&tRemote, TASK_REQUEST_RESTART, 0, 0, 0, 0, 0);
  }
}
#endif

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PROBE_POWER_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pressed = LOW
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonHandler, FALLING);
#if defined(ARDUINO_ARCH_ESP32)
  initRequestQueue();
  xTaskCreatePinnedToCore(remoteThread, "remote", 4096, NULL, 1, NULL, 0);
#endif
  ts.startNow();                       // task timing starts here, at the end of setup()
}

void loop() {
  ts.execute();
}

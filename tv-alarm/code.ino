#include <IRremote.hpp>

const int IR_PIN = 11;
const int BUZZER_PIN = 8;
const int RED_PIN = 9;

// --- REPLACE WITH YOUR TV REMOTE'S CODES ---
const uint16_t TV_POWER_CODE = 0x8; // Code for TV Power button
const uint16_t DISARM_CODE   = 0x91; // Secret button to silence the alarm

bool alarmTriggered = false;
unsigned long alarmStartTime = 0;
const unsigned long ALARM_DURATION = 10000; // 10 seconds

// Variables for timer-free software buzzer
unsigned long lastWaveMicros = 0;
bool buzzerState = false;

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("TV Trap Armed!");
}

void loop() {
  // 1. Check for IR remote signal
  if (IrReceiver.decode()) {
    uint16_t cmd = IrReceiver.decodedIRData.command;
    if (cmd != 0) {
      Serial.print("Detected IR button: 0x");
      Serial.println(cmd, HEX);

      if (cmd == TV_POWER_CODE) {
        alarmTriggered = true;
        alarmStartTime = millis();
        Serial.println("ALARM TRIGGERED!");
      } 
      else if (cmd == DISARM_CODE) {
        alarmTriggered = false;
        digitalWrite(BUZZER_PIN, LOW);
        digitalWrite(RED_PIN, LOW);
        Serial.println("Alarm disarmed.");
      }
    }
    IrReceiver.resume();
  }

  // 2. Run the siren and flashing red LED without using tone()
  if (alarmTriggered) {
    if (millis() - alarmStartTime >= ALARM_DURATION) {
      alarmTriggered = false;
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(RED_PIN, LOW);
      Serial.println("Alarm finished. Ready again!");
    } else {
      // Alternate siren pitch and LED every 150ms
      bool highPitch = ((millis() / 150) % 2 == 0);
      digitalWrite(RED_PIN, highPitch ? HIGH : LOW);

      // Generate square wave manually using micros()
      // 416 us = ~1200 Hz, 625 us = ~800 Hz
      unsigned long halfPeriod = highPitch ? 416 : 625;
      if (micros() - lastWaveMicros >= halfPeriod) {
        lastWaveMicros = micros();
        buzzerState = !buzzerState;
        digitalWrite(BUZZER_PIN, buzzerState);
      }
    }
  }
}

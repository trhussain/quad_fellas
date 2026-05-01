// Include necessary libraries and headers
#include <radio.h>
#include "quad_remote.h"  // Header file with pin definitions and setup
#include <serLCD.h>
#include "pin_def.h"
#include "communication_handler.h"
#include <FastLED.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <QuadClass_LSM6DSOX.h>
#include <Adafruit_Simple_AHRS.h>

struct pidOutputs {
  int pitch;
  int yaw;
  int roll;
} pidOutput;

CommunicationHandler comHandler;
unsigned long lastSignalTime = 0;
unsigned long timeoutInterval = 1000;  // 2 seconds timeout

// Variables to measure loop time
unsigned long loopStartTime = 0; 
float timeDelta = 0.00;

void setup() {
  Serial.begin(19200);
  mot_setup();
  disarmMotors();

  led_setup();
  analogReference(INTERNAL);
  pinMode(BATTERY_SENSE_PIN, INPUT);
  comHandler.setupRadio();
  setupSensor();
  // check statement here print_offset_data();;
  // blinkLEDs(800, 1);

  loopStartTime = millis();  // Initialize loop timer
}

void loop() {

  timeDelta = millis() - loopStartTime;
  loopStartTime = millis();

  calc_cf_angle(timeDelta);

  // enables viewing of mot power when disarmed for testing
  float mot0 = comHandler.myRemoteData.throttle - pidOutput.pitch + pidOutput.yaw - pidOutput.roll;
  float mot1 = comHandler.myRemoteData.throttle - pidOutput.pitch - pidOutput.yaw + pidOutput.roll;
  float mot2 = comHandler.myRemoteData.throttle + pidOutput.pitch - pidOutput.yaw - pidOutput.roll;
  float mot3 = comHandler.myRemoteData.throttle + pidOutput.pitch + pidOutput.yaw + pidOutput.roll;
  // verifies loop time not heavily effected by quad->remote RC 
  Serial.println("loop time: " + String(timeDelta));
  // comHandler.quadSendData(mot0, mot1, mot2, mot3, timeDelta*100, 5);
  // printRemoteData();
  if (comHandler.myRemoteData.throttle != 0 && comHandler.myRemoteData.states) {
    pid_pitch_calc(false);
    yaw_pid_calc(false);
    roll_pid_calc(false);
    
    analogWrite(motors[0], constrain(mot0, 0, 255));
    analogWrite(motors[1], constrain(mot1, 0, 255));
    analogWrite(motors[2], constrain(mot2, 0, 255));
    analogWrite(motors[3], constrain(mot3, 0, 255));

    // EVERY_N_MILLIS(50) {
    //   Serial.print(" throt: " + String(comHandler.myRemoteData.throttle - pidOutput.pitch) + " " + String(comHandler.myRemoteData.throttle + pidOutput.pitch));
    // }

  } else {
    analogWrite(motors[0], 0); analogWrite(motors[1], 0); analogWrite(motors[2], 0); analogWrite(motors[3], 0);
    pid_pitch_calc(true);
    yaw_pid_calc(true);
    roll_pid_calc(true);
  }

  // Check if any data is available
  if (rfAvailable() >= sizeof(comHandler.myRemoteData)) {
    lastSignalTime = millis();  
    if (comHandler.verifyMagicCheckSum()) { // Information being received & read or rejected within this check 
        led_arm();                  

      if (comHandler.myRemoteData.states) { // Armed State
        digitalWrite(PRETTY_LEDS, HIGH);  
      } else { // Dismared State
        disarmMotors();
      }
    }
  }
  
  // // Handle timeout (no signal received for more than timeoutInterval)
  if (millis() - lastSignalTime > timeoutInterval) {
    disarmMotors();
    led_low();
  }

}

float printLoopTime(unsigned long &loopStartTime) {
  unsigned long currentMillis = millis();          // Get current time
  unsigned long loopDuration = currentMillis - loopStartTime;  // Calculate loop time
  // Serial.print("Loop time: ");
  // Serial.println(loopDuration);
  loopStartTime = currentMillis;  // Update loopStartTime with the current time
  return loopDuration / 1000.0;
}
void printRemoteData() {
    Serial.println("========== Remote Data ==========");
    Serial.print("Throttle: "); Serial.println(comHandler.myRemoteData.throttle);
    Serial.print("Yaw:      "); Serial.println(comHandler.myRemoteData.yaw);
    Serial.print("Pitch:    "); Serial.println(comHandler.myRemoteData.pitch);
    Serial.print("Roll:     "); Serial.println(comHandler.myRemoteData.roll);
    Serial.print("States:   "); Serial.println(comHandler.myRemoteData.states);

    Serial.print("Kp:       "); Serial.println(static_cast<float>(comHandler.myRemoteData.kp) / 100.0, 2); // Descale to original float
    Serial.print("Ki:       "); Serial.println(static_cast<float>(comHandler.myRemoteData.ki) / 100.0, 2);
    Serial.print("Kd:       "); Serial.println(static_cast<float>(comHandler.myRemoteData.kd) / 100.0, 2);

    Serial.println("=================================");
}

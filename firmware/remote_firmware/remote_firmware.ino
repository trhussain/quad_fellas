#include <radio.h>
#include "quad_remote.h"      // Header file with pin definitions and setup
#include <serLCD.h>
#include <FastLED.h>
#include <EEPROM.h>
#include "communication_handler.h"
#include "remoteheader.h"

// ----- LCD -----
SerLCD mylcd;
CommunicationHandler comHandler;

extern trimmStick myTrim; 
unsigned long loopStartTime = 0; 

// ----- USER INTERACTION -----
void knob_update();
void knob_pressed(bool);

void btn_left_pressed(bool down);
void btn_right_pressed(bool down);
void btn_center_pressed(bool down);
// ----- STICKS -----

int maxDegCmd = 20;

struct stickVals {
    int throttle;
    int yaw;
    int pitch;
    int roll;

    int tMax;
    int tMin;
    int yMax;
    int yMin;
    int pMax;
    int pMin;
    int rMax;
    int rMin;
} myStickVal;
enum eepromAddress {
    TMAX = 0,        // Start at 0
    TMIN = 2,        // Offset by 2 bytes (size of int)
    YMAX = 4,        // Next 2 bytes for the next int
    YMIN = 6,
    PMAX = 8,
    PMIN = 10,
    RMAX = 12,
    RMIN = 14,
    P_pitch = 20,
    I_pitch = 24, 
    D_pitch = 28,
    P_roll = 32,
    I_roll = 36, 
    D_roll = 40,
    P_yaw = 44,
    I_yaw = 48, 
    D_yaw = 52,
};

struct kPID  {
  float P = 0.0; // edit so it gets from eeprom values !!
  float I = 0.0;
  float D = 0.0;
} myPID, myPID_pitch, myPID_roll, myPID_yaw;


enum page {
  pitch,
  roll, 
  yaw,
  trimming
} 
myPage = pitch;


enum remotestates {
    DISARMED,
    CALIBRATING,
    ARMED
} remotestate = DISARMED, previousremotestate = DISARMED;

unsigned long previousDataMillis = 0; // Global variable to store last time checked
unsigned long previousLCDMillis = 0; // Separate variable for LCD updates
unsigned long lastDataReceivedMillis = 0; // Time when last valid data was received
unsigned long timeoutInterval = 3000;     // 1 second timeout for data reception
int RCbatperc = 0;
float delta = 0.00;

void setup() {
    Serial.begin(19200);
    analogReference(INTERNAL);
    pinMode(BATTERY_SENSE_PIN, INPUT);
    quad_remote_setup();
    comHandler.setupRadio();
    Serial.println("starting up");
    lcd.clear();
    ctrller_setup();

    EEPROM.get(TMAX, myStickVal.tMax);
    EEPROM.get(TMIN, myStickVal.tMin);
    EEPROM.get(YMAX, myStickVal.yMax);
    EEPROM.get(YMIN, myStickVal.yMin);
    EEPROM.get(PMAX, myStickVal.pMax);
    EEPROM.get(PMIN, myStickVal.pMin);
    EEPROM.get(RMAX, myStickVal.rMax);
    EEPROM.get(RMIN, myStickVal.rMin);


    // change to save myPID_pitch, myPID_roll, myPID_yaw, and save those values instead of myPID struct

    EEPROM.get(P_pitch, myPID.P);
    EEPROM.get(I_pitch, myPID.I);
    EEPROM.get(D_pitch, myPID.D);


    EEPROM.get(P_pitch, myPID_pitch.P);
    EEPROM.get(I_pitch, myPID_pitch.I);
    EEPROM.get(D_pitch, myPID_pitch.D);

    EEPROM.get(P_roll, myPID_roll.P);
    EEPROM.get(I_roll, myPID_roll.I);
    EEPROM.get(D_roll, myPID_roll.D);
    
    EEPROM.get(P_yaw, myPID_yaw.P);
    EEPROM.get(I_yaw, myPID_yaw.I);
    EEPROM.get(D_yaw, myPID_yaw.D);
    displaySwap();
    knob1.setCurrentPos(static_cast<int>(myPID.P * 100));  // Store as integer scaled by 10
}

void loop() {
  delta = printLoopTime(loopStartTime);

  // Receive data from quad copter, used for automatic timeout 
  // if (rfAvailable()) {
  //     comHandler.remoteReadData();  
  //       if (comHandler.verifyMagic()) {
  //         // Serial.println("verified!");
  //         float quad_delta =  (comHandler.myQuadData.quad_loop_time) / 100.0;
  //         Serial.println("Quad data: " + String(quad_delta));
  //     }
  // // }
  //   // comHandler.printData();
  // }

  // PID/Trimming control 
  if(remotestate != CALIBRATING) { 
     knob_update();
  }


  if (remotestate == DISARMED) {
      // Link all display updates (outside of calibration) to knob_update func
      comHandler.remoteSendData(myStickVal.throttle, myStickVal.yaw, myStickVal.pitch, myStickVal.roll, mapRemoteState(remotestate),  myPID.P, myPID.I,myPID.D, myPage);
      if (is_pressed(BUTTON1_PIN)) {
          lcd.clear();
          remotestate = CALIBRATING;
          myStickVal.tMax = 500; myStickVal.tMin = 500;
          myStickVal.yMax = 500; myStickVal.yMin = 500;
          myStickVal.pMax = 500; myStickVal.pMin = 500;
          myStickVal.rMax = 500; myStickVal.rMin = 500;
      }
      getStickVals();

      if (myStickVal.throttle < 3 && myStickVal.yaw > maxDegCmd - 5 && myStickVal.roll < maxDegCmd + 5 && myStickVal.pitch > maxDegCmd - 5) {
        lcd.clear();
        remotestate = ARMED;
        displaySwap();
      }

  } else if (remotestate == CALIBRATING) {
      lcd.setFastBacklight(0,255,0);

      updateStickRange(analogRead(PIN_THROTTLE), &myStickVal.tMax, &myStickVal.tMin);
      updateStickRange(analogRead(PIN_YAW), &myStickVal.yMax, &myStickVal.yMin);
      updateStickRange(analogRead(PIN_PITCH), &myStickVal.pMax, &myStickVal.pMin);
      updateStickRange(analogRead(PIN_ROLL), &myStickVal.rMax, &myStickVal.rMin);

      if (isTimePassed(250, previousLCDMillis)) { // Check if 250 milliseconds have passed for LCD updates
          lcd.setCursor(0, 0);
          lcd.print(myStickVal.tMax);
          lcd.setCursor(0, 1);
          lcd.print(myStickVal.tMin);

          lcd.setCursor(4, 0);
          lcd.print(myStickVal.yMax);
          lcd.setCursor(4, 1);
          lcd.print(myStickVal.yMin);

          lcd.setCursor(8, 0);
          lcd.print(myStickVal.pMax);
          lcd.setCursor(8, 1);
          lcd.print(myStickVal.pMin);

          lcd.setCursor(12, 0);
          lcd.print(myStickVal.rMax);
          lcd.setCursor(12, 1);
          lcd.print(myStickVal.rMin);
      }

      if (is_pressed(BUTTON2_PIN)) { // Exit out of calibration
          lcd.clear();
          remotestate = DISARMED;
          displaySwap();
          EEPROM.put(TMAX, myStickVal.tMax);
          EEPROM.put(TMIN, myStickVal.tMin);
          EEPROM.put(YMAX, myStickVal.yMax);
          EEPROM.put(YMIN, myStickVal.yMin);
          EEPROM.put(PMAX, myStickVal.pMax);
          EEPROM.put(PMIN, myStickVal.pMin);
          EEPROM.put(RMAX, myStickVal.rMax);
          EEPROM.put(RMIN, myStickVal.rMin);

      }

  } else if (remotestate == ARMED) {
      // Link all display updates (outside of calibration) to knob_update func
    
      delay(50);
      getStickVals();
      // -----------------------------------------------------------------------
      // updateDisplay();

      comHandler.remoteSendData(myStickVal.throttle,
                                myStickVal.yaw,
                                myStickVal.pitch,
                                myStickVal.roll,
                                mapRemoteState(remotestate), myPID.P, myPID.I, myPID.D, myPage);

      if (is_pressed(BUTTON2_PIN)) { // Exit out of armed state
          lcd.clear();
          remotestate = DISARMED;
          comHandler.remoteSendData(myStickVal.throttle, 
                                    myStickVal.yaw, 
                                    myStickVal.pitch,
                                    myStickVal.roll,
                                    mapRemoteState(remotestate), myPID.P, myPID.I,myPID.D, myPage);
          displaySwap();
      }
      
  }

  // // Automatic Disarming - Disabled for now 
  // if (millis() - lastDataReceivedMillis > timeoutInterval && remotestate != CALIBRATING) {
  //   if (remotestate != DISARMED) {
  //       Serial.println("Timeout! Disarming...");
  //       remotestate = DISARMED;
  //   }
  // }
  // lastDataReceivedMillis = millis();


}


float printLoopTime(unsigned long &loopStartTime) {
  unsigned long currentMillis = millis();          // Get current time
  unsigned long loopDuration = currentMillis - loopStartTime;  // Calculate loop time
  // Serial.print("Loop time: ");
  // Serial.println(loopDuration);
  loopStartTime = currentMillis;  // Update loopStartTime with the current time
  return loopDuration / 1000.0;
}

void updateStickRange(int val, int *max, int *min) {
    if (val > *max)
        *max = val;
    if (val < *min)
        *min = val;
}

void getStickVals() {
    myStickVal.throttle = map(analogRead(PIN_THROTTLE), myStickVal.tMin, myStickVal.tMax, 0, 255);
    myStickVal.throttle = constrain(myStickVal.throttle, 0, 255);  // Clamp value between 0 and 255
  
    myStickVal.yaw = map(analogRead(PIN_YAW), myStickVal.yMin, myStickVal.yMax, -maxDegCmd, maxDegCmd) + myTrim.yaw;
    myStickVal.yaw = constrain(myStickVal.yaw, -maxDegCmd, maxDegCmd);
    
    myStickVal.pitch = map(analogRead(PIN_PITCH), myStickVal.pMin, myStickVal.pMax, -maxDegCmd, maxDegCmd) + myTrim.pitch;
    myStickVal.pitch = constrain(myStickVal.pitch, -maxDegCmd, maxDegCmd);
    
    myStickVal.roll = map(analogRead(PIN_ROLL), myStickVal.rMin, myStickVal.rMax, maxDegCmd, -maxDegCmd) - myTrim.roll;
    myStickVal.roll = constrain(myStickVal.roll, -maxDegCmd, maxDegCmd);
   
    myStickVal.throttle = (myStickVal.throttle < 2) ? 0 : myStickVal.throttle;
    myStickVal.pitch    = (abs(myStickVal.pitch) < 2) ? 0 : myStickVal.pitch;
    myStickVal.roll     = (abs(myStickVal.roll) < 2) ? 0 : myStickVal.roll;
    myStickVal.yaw      = (abs(myStickVal.yaw) < 2) ? 0 : myStickVal.yaw;
    // Serial.println(String(myStickVal.throttle) + " " + String(myStickVal.pitch) + " " + String(myStickVal.roll) + " " + String(myStickVal.yaw));

}


bool isTimePassed(unsigned long interval, unsigned long previousMillis) {
    unsigned long currentMillis = millis(); 
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis; 
        return true; 
    }
    return false; 
}


int mapRemoteState(remotestates state) {
    if (state == ARMED) {
        return 1;
    } else {
        return 0;  // For DISARMED and CALIBRATING
    }
}

// void printGimbleData() {
//     Serial.println("========== Remote Data ==========");
//     Serial.print("Throttle: "); Serial.println(myStickVal.throttle);
//     Serial.print("Yaw:      "); Serial.println(myStickVal.yaw);
//     Serial.print("Pitch:    "); Serial.println(myStickVal.pitch);
//     Serial.print("Roll:     "); Serial.println(myStickVal.roll);
//     Serial.print("States:   "); Serial.println(comHandler.myRemoteData.states);

//     Serial.println("========== Trim Data ==========");


//     Serial.print("Yaw: "); Serial.println(myTrim.yaw);
//     Serial.print("Pitch: "); Serial.println(myTrim.pitch);

//     Serial.print("Roll: "); Serial.println(myTrim.roll);
// }




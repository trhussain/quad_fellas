#include <radio.h>
#include "quad_remote.h"      // Header file with pin definitions and setup
#include <serLCD.h>
#include <FastLED.h>
#include <EEPROM.h>
#include "communication_handler.h"

// ----- LCD -----
SerLCD mylcd;
CommunicationHandler comHandler;
void knob_update();
void knob_pressed(bool);

void btn_left_pressed(bool down);
void btn_right_pressed(bool down);
void btn_center_pressed(bool down);

int pPos = 0, iPos = 6, dPos = 12;
int row = 2;

int selectedPID = 0; // 0 = P, 1 = I, 2 = D 

struct PID {
  double P = 0;
  double I = 0;
  double D = 0;
};

PID myPID;


// Track previous values to detect digit changes
int previousP = 0;
int previousI = 0;
int previousD = 0;


void setup() {

  
  // Initialize Serial Monitor
  Serial.begin(9600);
  quad_remote_setup();
  Serial.println("starting up");
  lcd.clear();
  // Set up the LCD
  
  ctrller_setup();
  // Display initial PID values
  displayPID();
}

void loop() {
  knob_update();

  printkPID();

  delay(100);
}


void ctrller_setup() {
  // Controls the rotating pot pin & press
  // knobs_update_cb = knob_update; 
  knob1_btn_cb = knob_pressed;

  // Left & right buttons to select which PID parameter to edit
  btn_left_cb = btn_left_pressed;
  btn_right_cb = btn_right_pressed;
	btn_center_cb =  btn_center_pressed;

  // knob_update(); // Initialize the knob
}

void kPIDTuner() { 
  displayPID();
}

void displayPID() { 
  // Clear only the second row each time to prevent ghost characters
  lcd.setCursor(0, 1);
  // lcd.print("                "); // Clear second row by filling with spaces
  // if (selectedPID == 0) lcd.print("*");
  // Set the cursor and print "Disarmed" on the first row
  lcd.setCursor(0, 0);
  lcd.print("Disarmed"); 

  // Display each PID value with specific positioning
  lcd.setCursor(9, 0);
  lcd.print("P:");
  lcd.print(myPID.P);
  // lcd.print(" "); // Add space to clear any leftover characters

  lcd.setCursor(0, 1);
  lcd.print("I:");
  lcd.print(myPID.I);
  // lcd.print(" "); // Add space to clear any leftover characters

  lcd.setCursor(9, 1);
  lcd.print("D:");
  lcd.print(myPID.D);
  lcd.print(" "); // Add space to clear any leftover characters
}


void knob_update() {
  Serial.print("Knob: ");
  Serial.println(knob1.getCurrentPos());
  
  // Adjust the selected PID parameter based on knob position
  float knobPos = knob1.getCurrentPos() / 10.0;
  switch (selectedPID) {
    case 0: myPID.P = knobPos; break;
    case 1: myPID.I = knobPos; break;
    case 2: myPID.D = knobPos; break;

  }

  bool shouldClear = false;
  if ((myPID.P < 10 && previousP >= 10) || (myPID.P >= 10 && previousP < 10)) {
    shouldClear = true;
  }
  if ((myPID.I < 10 && previousI >= 10) || (myPID.I >= 10 && previousI < 10)) {
    shouldClear = true;
  }
  if ((myPID.D < 10 && previousD >= 10) || (myPID.D >= 10 && previousD < 10)) {
    shouldClear = true;
  }

  // Update previous values
  previousP = myPID.P;
  previousI = myPID.I;
  previousD = myPID.D;

  // Clear LCD if there was a transition from double to single digits
  if (shouldClear) {
    lcd.clear();
  }

  displayPID(); // Update display with new values
}

void knob_pressed(bool down) {
  if (down) {
    Serial.println("Knob pressed down");
    knob1.setCurrentPos(0); // Reset the knob position when pressed
    lcd.clear();
  } else {
    Serial.println("Knob released");    
  }
}

float getPID_value() { 
    switch (selectedPID) {
      case 0: return myPID.P*10; break;
      case 1: return myPID.I*10; break;
      case 2: return myPID.D*10; break;

  }
}
void btn_left_pressed(bool down) {
  if (down) {
    Serial.println("Left button down");
    selectedPID = (selectedPID + 2) % 3; // Select previous PID parameter

    knob1.setCurrentPos(getPID_value()); // Reset the knob position when pressed
    lcd.clear();

    displayPID();
  } else {
    Serial.println("Left button up");
  }
}

void btn_right_pressed(bool down) {
  if (down) {
    Serial.println("Right button down");
    selectedPID = (selectedPID + 1) % 3; // Select next PID parameter
    knob1.setCurrentPos(getPID_value()); // Reset the knob position when pressed
    lcd.clear();

    displayPID();
  } else {
    Serial.println("Right button up");    
  }
}

void printkPID() { 
  Serial.println("P: " + String(myPID.P) + ", I: " + String(myPID.I) +  ", D: " + String(myPID.D) );
}

void btn_center_pressed(bool down) {
	if(down) {
		Serial.println("center down");
	  lcd.clear();
	} else {
		Serial.println("center up");    
	}
}

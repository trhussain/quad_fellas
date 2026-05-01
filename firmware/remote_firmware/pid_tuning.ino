#include "remoteheader.h"

void knob_update();
void knob_pressed(bool);


void btn_up_pressed(bool down);
void btn_down_pressed(bool down);
void btn_left_pressed(bool down);
void btn_right_pressed(bool down);
void btn_center_pressed(bool down);

int pPos = 0, iPos = 6, dPos = 12;
int row = 2;

int selectedPID = 0;  // 0 = P, 1 = I, 2 = D

// Track previous values to detect digit changes
float prevP = 0.0;
float prevI = 0.0;
float prevD  = 0.0;
const float tolerance = 0.001; // Define tolerance level
// Track previous trim values for change detection TRIM 
int prevPitch = 0;
int prevRoll = 0;
int prevYaw = 0;

trimmStick myTrim;  // Define the actual myTrim variable here


float knobPos; 
bool blinkState = false;


void ctrller_setup() {
  // Controls the rotating pot pin & press
  // knobs_update_cb = knob_update;
  knob1_btn_cb = knob_pressed;

  // Left & right buttons to select which PID parameter to edit
  btn_up_cb = btn_up_pressed;
  btn_down_cb = btn_down_pressed;
  btn_left_cb = btn_left_pressed;
  btn_right_cb = btn_right_pressed;
  btn_center_cb = btn_center_pressed;
  selectedPID = 0;

  // knob_update(); // Initialize the knob
}


void updateDisplay() {


  if (previousremotestate != remotestate) { 
    if (remotestate == DISARMED){ 
        lcd.setCursor(0, 0);
        lcd.print("DIS:");     
        lcd.setFastBacklight(0,0,255);  //  But the best thing for speed & efficiency is to never clear the display but merely update the needed portions of the display, home is very slow 
  
      }
    else if (remotestate == ARMED) { 
        lcd.setCursor(0, 0);
        lcd.print("ARM:");
        lcd.setFastBacklight(255,0,0);
      }
      previousremotestate = remotestate;
  }

 

  if ( myPage == pitch || myPage == roll || myPage == yaw) {
    // Display each PID value with specific positioning
    if (fabs(myPID.P - prevP) > tolerance) {
        lcd.setCursor(10,0);
        lcd.print("P:");
        lcd.print("   "); 
        lcd.setCursor(12, 0); 
        lcd.print(myPID.P); 
        prevP = myPID.P; 

    }

    // Check if I has changed beyond the tolerance
    if (fabs(myPID.I - prevI) > tolerance) {
        lcd.setCursor(0,1);
        lcd.print("I:");
        lcd.print("    ");
        lcd.setCursor(2, 1); 
        lcd.print(myPID.I); 
        prevI = myPID.I; // Update stored previous value


    }

    // Check if D has changed beyond the tolerance
    if (fabs(myPID.D - prevD) > tolerance) {
        lcd.setCursor(10,1);
        lcd.print("D:");
        lcd.print("   "); 
        lcd.setCursor(12, 1); 
        lcd.print(myPID.D); 
        prevD = myPID.D; 


    } 
  } else { // page == trim 


    updateTrimDisplay();

  }
}


void updateTrimDisplay() {
    // Update Pitch
    if (myTrim.pitch != prevPitch) {
        lcd.setCursor(11, 0); 
        lcd.print("    "); 
        lcd.setCursor(11, 0); 
        lcd.print(myTrim.pitch);
        prevPitch = myTrim.pitch; 
    }

    // Update Roll
    if (myTrim.roll != prevRoll) {
        lcd.setCursor(2, 1); 
        lcd.print("    "); 
        lcd.setCursor(2, 1);
        lcd.print(myTrim.roll); 
        prevRoll = myTrim.roll; 
    }

    // Update Yaw
    if (myTrim.yaw != prevYaw) {
        lcd.setCursor(11, 1); 
        lcd.print("    ");
        lcd.setCursor(11, 1);
        lcd.print(myTrim.yaw);
        prevYaw = myTrim.yaw;
    }
}



void displaySwap() { 
  lcd.clear();
  pidSel(selectedPID);

  if (remotestate == ARMED) { 
      lcd.setCursor(0, 0);
      lcd.print("A:");
      lcd.setFastBacklight(255,0,0);
  }
  else if (remotestate == DISARMED) { 
      lcd.setCursor(0, 0);
      lcd.print("D:");     
      lcd.setFastBacklight(0,0,255);
  }
  switch (myPage) {
    case pitch:
        lcd.print("PI");
        myPID_pitch = myPID;
 
        break;
    case roll:
        lcd.print("RO");
        myPID_roll = myPID;

        break;
    case yaw:
        lcd.print("YA");
        myPID_yaw = myPID;

        break;
    default:
        break;
  }
  if (myPage == pitch || myPage == roll || myPage == yaw) {
    lcd.setCursor(10,0);
    lcd.print("P:");
    lcd.print("    "); 
    lcd.setCursor(12, 0);
    lcd.print(myPID.P);
    lcd.setCursor(0,1);
    lcd.print("I:");
    lcd.print("    "); 
    lcd.setCursor(2, 1); 
    lcd.print(myPID.I);

    lcd.setCursor(10,1);
    lcd.print("D:");
    lcd.print("    "); 
    lcd.setCursor(12, 1); 
    lcd.print(myPID.D); 

  }



  else {
      lcd.setCursor(5, 0);
      lcd.print(" ");
      lcd.setCursor(9, 0);
      lcd.print("P:");
      lcd.print(myTrim.pitch);
      // lcd.print(" "); // add space to clear any leftover characters
      lcd.setCursor(0, 1);
      lcd.print("R:");
      lcd.print(myTrim.roll);
      // Serial.print("Trim roll: "); Serial.println(myTrim.roll);
      // lcd.print(" "); //  space to clear characters
      lcd.setCursor(9, 1);
      lcd.print("Y:");
      lcd.print(myTrim.yaw);
    }
}

void knob_update() {

  // Adjust the selected PID parameter based on knob position
  if (myPage == pitch || myPage == roll || myPage == yaw) {
    
    if (knob1.getCurrentPos() < 0.00) {
        knob1.setCurrentPos(0);
    }
    knobPos = knob1.getCurrentPos() / 100.0;

    if (myPage == pitch) { 

      
    }
    switch (selectedPID) {
      case 0: myPID.P = knobPos; break;
      case 1: myPID.I = knobPos; break;
      case 2: myPID.D = knobPos; break;
    }

    switch (myPage) {
      case pitch: myPID_pitch = myPID; break;
      case roll: myPID_roll = myPID; break;
      case yaw: myPID_yaw = myPID; break;
    }

    EVERY_N_MILLIS(10000) { 

            EEPROM.put(P_pitch, myPID_pitch.P);
            EEPROM.put(I_pitch, myPID_pitch.I);
            EEPROM.put(D_pitch, myPID_pitch.D);
  
            EEPROM.put(P_roll, myPID_roll.P);
            EEPROM.put(I_roll, myPID_roll.I);
            EEPROM.put(D_roll, myPID_roll.D);

            EEPROM.put(P_yaw,myPID_yaw.P);
            EEPROM.put(I_yaw,myPID_yaw.I);
            EEPROM.put(D_yaw,myPID_yaw.D);

      }
    
    

    updateDisplay();  // Update display with new values
    

  } 
  else { // Trimming page

    myTrim.yaw = knob1.getCurrentPos();

    updateDisplay();
    
  }
}


void knob_pressed(bool down) {  // page swapper
  if (down) {

  } else {
    if (myPage == pitch) { // pitch -> roll

      myPID = myPID_roll;
      selectedPID = 0;

      knob1.setCurrentPos(getPID_value());
      myPage = roll;
      lcd.clear();
      displaySwap();
    } 
    else if (myPage == roll) { // roll -> yaw

      myPID = myPID_yaw;
      selectedPID = 0;
      knob1.setCurrentPos(getPID_value());
      myPage = yaw;
      lcd.clear();
      displaySwap();
    }

    else if (myPage == yaw) { // yaw -> trim
      myPID = myPID_pitch;

      selectedPID = 0;
      knob1.setCurrentPos(myTrim.yaw);
      myPage = trimming; // CHANGE BACK TO TRIM, REMOVED FOR DEBUGGING
      lcd.clear();
      displaySwap();

    }
    else { // trim -> pitch
      myPID = myPID_pitch;
      selectedPID = 0;
      knob1.setCurrentPos(getPID_value());
      myPage = pitch;

      displaySwap();
    }
  }
}

void btn_left_pressed(bool down) {
  if (down) {
    Serial.println("Left button down");

  } else {
    myTrim.roll -= 1;
  }
}

void btn_right_pressed(bool down) {
  if (down) {


  } else {
    myTrim.roll += 1;
  }
}



void btn_up_pressed(bool down) {
  if (down) {
  } 
  else {
        myTrim.pitch -= 1;
  }
}

void btn_down_pressed(bool down) {
  if (down) {
  } 
  else {
    myTrim.pitch += 1;
  }
}

void btn_center_pressed(bool down) {
  if (down) {

  } else if (myPage == pitch || myPage == roll || myPage == yaw){
      selectedPID = (selectedPID + 1) % 3;  // Select next PID parameter
      knob1.setCurrentPos(getPID_value());  // Reset the knob position when pressed
      // lcd.setCursor(9,0);
      // lcd.print("P:");

      // lcd.setCursor(0,1);
      // lcd.print("I:");

      // lcd.setCursor(9,1);
      // lcd.print("D:");
      pidSel(selectedPID);

      updateDisplay();
  }
}


void pidSel(int selectedPID) { 
    lcd.setCursor(4, 0);
    if (selectedPID == 0) {
        lcd.print(" P");

    } 
    else if (selectedPID == 1) {
        lcd.print(" I");

    } 
    else {

        lcd.print(" D");
 
    }
}


float getPID_value() {
  switch (selectedPID) {
    case 0: return myPID.P * 100; break;
    case 1: return myPID.I * 100; break;
    case 2: return myPID.D * 100; break;
  }
}



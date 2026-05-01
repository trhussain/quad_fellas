#include "radio.h"
#include "pin_def.h"

#include "communication_handler.h"
CommunicationHandler myCom;

void setup()
{
    Serial.begin(9600);  // Start up serial
    myCom.setupRadio();

    // rfBegin(19);  // Initialize ATmega128RFA1 radio on channel 11 (can be 11-26)

    mot_setup();

    Serial.println("Echo bytes from the radio");
}

void loop()
{
    myCom.readData();
    // if (rfAvailable())  // If there is a radio signal available...
    // {
    //     char a = rfRead();  // Read the received character
    //     rfWrite(a);  // Echo the received character back via radio (for debugging)
    //     Serial.write(a);

    //     if (a == '5')  
    //     {
    //         Serial.println("Running motors for quadcopter");
    //         mot_run();
    //     }
    //     else
    //     {
    //         Serial.println("No motor action triggered");
    //     }
    // }
}

// quadcopter motor setup

void mot_setup() {
    pinMode(motors[0], OUTPUT); 
    pinMode(motors[1], OUTPUT); 
    pinMode(motors[2], OUTPUT); 
    pinMode(motors[3], OUTPUT); 
}

void mot_run() {
    int waitTime = 500;  
    for (int x = 0; x < 4; x++) {
        analogWrite(motors[x], 20);  
        delay(waitTime); 
        analogWrite(motors[x], 0);  
        delay(waitTime);  
    }
}


//quad copter 
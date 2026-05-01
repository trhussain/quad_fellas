#include "radio.h"
#include "communication_handler.h"
#include "quad_remote.h"      // Header file with pin definitions and setup

CommunicationHandler myCom;
void setup()
{
  Serial.begin(9600);  // Start up serial
  quad_remote_setup();

  // rfBegin(19);  // Initialize ATmega128RFA1 radio on channel 11 (can be 11-26)

  myCom.setupRadio();
  // Send a message to other RF boards on this channel
  rfPrint("ATmega128RFA1 Dev Board Online!\r\n");
}

void loop()
{
  myCom.sendData();
  // uint8_t b[256];
  // int len;
  // if (len = rfAvailable())  // If serial comes in...
  // {
  //   rfRead(b, len);
  //   b[len] = 0;
  //   Serial.write((char *)b);
  // }

  // if (len = Serial.available()) {
  //   for (int i = 0; i < len; i++) {
  //     b[i] = Serial.read(); 
  //   }
  //   rfWrite(b, len); // ...send it out the radio.
  // }
}



// rc 
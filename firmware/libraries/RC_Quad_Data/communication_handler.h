#ifndef COMMUNICATION_HANDLER_H
#define COMMUNICATION_HANDLER_H

#include <Arduino.h>
#include <SerLCD.h>
#include "radio.h"
#include <FastLED.h> // ignore 

class CommunicationHandler {
public:
    CommunicationHandler();

    struct remoteData {
        uint8_t magicNumber;
        uint8_t checksum;

        uint8_t throttle;
        int8_t yaw;
        int8_t pitch;
        int8_t roll;
        int8_t states;
        
        uint8_t pid_axis;

        int16_t kp;
        int16_t ki;
        int16_t kd;
        
      
    } myRemoteData, dummyData;

    struct quadData {
        uint8_t magicNumber;

        uint16_t output_power_1;
        uint16_t output_power_2;
        uint16_t output_power_3;
        uint16_t output_power_4;
        uint16_t roll_reading;
        uint8_t quad_loop_time;
        
    }myQuadData;

    void printData();
    void setupRadio();

    bool verifyMagicCheckSum();
    bool verifyMagic();

    void quadSendData(float pwr1, float pwr2, float pwr3, float pwr4, float quad_loop_time_, int roll_readin_);
    void quadReadData();

    void remoteSendData(int throt, int ya, int pit, int ro, int stat, float p, float i, float d, int _pid_axis);
    void remoteReadData();

    void printDummyData();
    int calculateChecksum(const remoteData& data);




private:
    static const int channelNumber = 20; // 
    static const uint8_t magicNumberValue = 0xAA; // 0xCD is original


    uint8_t remoteDataBuffer[sizeof(remoteData)];
    uint8_t quadToRemoteBuffer[sizeof(quadData)];

   
    void printRemoteDataBuffer();
    // Helper function (?????)
    int calculateChecksum();
};

#endif
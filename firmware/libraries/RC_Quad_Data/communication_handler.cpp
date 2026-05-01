#include "communication_handler.h"

CommunicationHandler::CommunicationHandler() : 
    myRemoteData{magicNumberValue, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 
    myQuadData{magicNumberValue, 0, 0, 0, 0, 0, 0} {


}

void CommunicationHandler::setupRadio() {
    rfBegin(channelNumber);

}

bool CommunicationHandler::verifyMagicCheckSum() {
    // Verify magic number
    // memset(remoteDataBuffer, 0, sizeof(remoteDataBuffer));

    rfRead(remoteDataBuffer, sizeof(remoteData));
    memcpy(&dummyData, remoteDataBuffer, sizeof(remoteData));
    int calculatedChecksum = calculateChecksum(dummyData);



    if (remoteDataBuffer[0] != magicNumberValue) {
        // Serial.print("MAGIC NUMBER ERROR");
        // Serial.print("Received: ");
        // Serial.println(remoteDataBuffer[0]);
        // Serial.print("Expected: ");
        // Serial.println(magicNumberValue);
   
        rfFlush();
        return false;
    }

    // Verify checksum

    else if (dummyData.checksum != calculateChecksum(dummyData)) {
        
        Serial.println("Checksum mismatch");
        Serial.println("Recieved: " + String(dummyData.checksum));
        Serial.println("Expected: " + String(calculateChecksum(dummyData)));
        rfFlush();
        return false;
    }

    // If both checks pass
    else {          
        // Serial.println("pASSED");
        // Serial.print("Size of remoteData struct: ");
        // Serial.println(sizeof(remoteData));

        // Serial.print("Size of remoteDataBuffer: ");
        // Serial.println(sizeof(remoteDataBuffer));

        // Serial.print("Alignment of remoteData struct: ");
        // Serial.println(alignof(remoteData));
        // // Serial.print("Received: ");
        // Serial.println(remoteDataBuffer[0]);
        memcpy(&myRemoteData, remoteDataBuffer, sizeof(remoteData));
        return true;

    }
}


int CommunicationHandler::calculateChecksum(const remoteData& data) {
    // Serial.print("ki ki kd: ");
    // Serial.println(String(data.kp) + " " +  String(data.ki) + " " + String(data.kd)); 
    return data.kp ^ data.ki ^ data.kd; 
}

void CommunicationHandler::quadReadData(){
        // Serial.println("millis test print");

        // uint8_t remoteDataBuffer[sizeof(remoteData)];
        Serial.println("within quad data");
        printRemoteDataBuffer();
        Serial.println("--------------------------------");


}



void CommunicationHandler::remoteSendData(int _throttle, int _yaw, int _pitch, int _roll, int _state, float p, float i, float d, int _pid_axis) {

        myRemoteData.throttle = _throttle;
        myRemoteData.yaw = _yaw;
        myRemoteData.pitch = _pitch;
        myRemoteData.roll = _roll;
        myRemoteData.states = _state;
        myRemoteData.pid_axis = _pid_axis;
        myRemoteData.kp = static_cast<int16_t>(p * 100);  // Scale by 100 and then descale on the other end 
        myRemoteData.ki = static_cast<int16_t>(i * 100);
        myRemoteData.kd = static_cast<int16_t>(d * 100);



        myRemoteData.checksum = calculateChecksum(myRemoteData);

        // Serial.println("thorttle value" + String(myRemoteData.throttle));
// Serial.print("Sending kp: "); Serial.println(myRemoteData.kp);
// Serial.print("Sending ki: "); Serial.println(myRemoteData.ki);
// Serial.print("Sending kd: "); Serial.println(myRemoteData.kd);

        // uint8_t remoteDataBuffer[sizeof(remoteData)];
        memcpy(remoteDataBuffer, &myRemoteData, sizeof(remoteData));
        rfWrite(remoteDataBuffer, sizeof(remoteData));

        
}


bool CommunicationHandler::verifyMagic() {
    // Verify magic number
    if (remoteDataBuffer[0] != magicNumberValue) {
        Serial.println("Magic number mismatch RC" );
        Serial.println("Recieved: " + String(myQuadData.magicNumber));
        Serial.println("Expected: "  + String(magicNumberValue));
        rfFlush();
        return false;
    }


    else { 
        memcpy(&myQuadData, quadToRemoteBuffer, sizeof(quadData));
        return true;


    }
    // If both checks pass
}
void CommunicationHandler::quadSendData(float pwr1, float pwr2, float pwr3, float pwr4, float quad_loop_time_, int roll_readin_) { 
    // ensure loop time isnt to long 
    myQuadData.magicNumber = magicNumberValue;
    myQuadData.output_power_1 = pwr1;
    myQuadData.output_power_2 = pwr2;
    
    myQuadData.output_power_3 = pwr3;
    myQuadData.output_power_4 = pwr4;

    myQuadData.quad_loop_time = quad_loop_time_;
    myQuadData.roll_reading = roll_readin_;
    memcpy(quadToRemoteBuffer, &myQuadData, sizeof(myQuadData));
    rfWrite(quadToRemoteBuffer, sizeof(myQuadData));
}


void CommunicationHandler::remoteReadData(){


        rfRead(quadToRemoteBuffer, sizeof(quadData));


}


void CommunicationHandler::printData() { 
    Serial.print("magic number: "); Serial.println(myRemoteData.magicNumber);
}


void CommunicationHandler::printRemoteDataBuffer() {
    for (int i = 0; i < sizeof(remoteData); i++) {
        Serial.print(remoteDataBuffer[i], HEX); // Print each byte in hexadecimal
        Serial.print(" ");
    }
    Serial.println(); // Newline for readability
}

void CommunicationHandler::printDummyData() {
    Serial.println("----- Dummy Data -----");
    Serial.print("Magic Number: ");
    Serial.println(dummyData.magicNumber);

    Serial.print("Checksum: ");
    Serial.println(dummyData.checksum);

    Serial.print("Throttle: ");
    Serial.println(dummyData.throttle);

    Serial.print("Yaw: ");
    Serial.println(dummyData.yaw);

    Serial.print("Pitch: ");
    Serial.println(dummyData.pitch);

    Serial.print("Roll: ");
    Serial.println(dummyData.roll);

    Serial.print("States: ");
    Serial.println(dummyData.states);

    Serial.print("Kp: ");
    Serial.println(dummyData.kp);

    Serial.print("Ki: ");
    Serial.println(dummyData.ki);

    Serial.print("Kd: ");
    Serial.println(dummyData.kd);

    Serial.println("----------------------");
}

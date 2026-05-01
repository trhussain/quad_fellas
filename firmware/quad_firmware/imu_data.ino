// #include <vector>


// Create LSM9DS0 board instance.
QuadClass_LSM6DSOX lsm = QuadClass_LSM6DSOX();
Adafruit_Simple_AHRS *ahrs = NULL;
Adafruit_Sensor *_accel = NULL;
Adafruit_Sensor *_gyro = NULL;
Adafruit_Sensor *_mag = NULL;  // No Yaw orientation | Always NULL


#define RAD_TO_DEG 57.295779513082320876798154814105
quad_data_t orientation;

using namespace std;

const int offset_length = 100.0;
double offSetData[4][offset_length];  // Pitch, Pitch Rate, Roll, Roll rate 


unsigned long cfMillis = millis();

struct offset { 
  double accelPitchOffset = 0.0;
  double accelRollOffset = 0.0;
  double gyroPitchOffset = 0.0;
  double gyroRollOffset = 0.0;
} myOffSetData;

struct cf_angles { 
  float cf_pitch = 0.0;
  float cf_roll = 0.0;
  float yaw_rate = 0.0;
}myCfAngles;
float gain = 0.9;

unsigned long cMillis = millis();
unsigned long readTime = 1000;


void setupSensor()
{
  // Set data rate for G and XL.  Set G low-pass cut off.  (Section 7.12)
 // lsm.write8(XGTYPE, Adafruit_LSM9DS1::LSM9DS1_REGISTER_CTRL_REG1_G,  ODR_952 | G_BW_G_10 );  //952hz ODR + 63Hz cuttof

  // Enable the XL (Section 7.23)
  //lsm.write8(XGTYPE, Adafruit_LSM9DS1::LSM9DS1_REGISTER_CTRL_REG5_XL, XL_ENABLE_X | XL_ENABLE_Y | XL_ENABLE_Z);

  // Set low-pass XL filter frequency divider (Section 7.25)
  //lsm.write8(XGTYPE, Adafruit_LSM9DS1::LSM9DS1_REGISTER_CTRL_REG7_XL, HR_MODE | XL_LP_ODR_RATIO_9);
  

 // This only sets range of measurable values for each sensor.  Setting these manually (I.e., without using these functions) will cause incorrect output from the library.
 // lsm.setupAccel(Adafruit_LSM9DS1::LSM9DS1_ACCELRANGE_2G);
 //lsm.setupMag(Adafruit_LSM9DS1::LSM9DS1_MAGGAIN_4GAUSS);
 // lsm.setupGyro(Adafruit_LSM9DS1::LSM9DS1_GYROSCALE_245DPS);
  // delay(100);
  while (!lsm.begin_I2C()) {
    Serial.println("trying to connect to IMU");
  }
//  if (!lsm.begin_I2C()) {
    
    
//     Serial.println("Failed to find LSM6DSOX chip");
//     while (1) {
//       Serial.println("failed");
//       delay(10);
//     }
//   }
  _accel = lsm.getAccelerometerSensor();
  _gyro = lsm.getGyroSensor();
  ahrs = new Adafruit_Simple_AHRS(_accel, _mag, _gyro);
  filtering();
  // offsetAdjustment();
}




void offsetAdjustment() { 
  // Takes average of 1 seconds of data, filling up to 100 values, sets that too the offset for pitch, roll, pitch_rate, roll_rate
  int x = 0;
  while (x < offset_length ) { 
    if (ahrs->getQuadOrientation(&orientation)){
        myOffSetData.accelPitchOffset += orientation.pitch;
        myOffSetData.accelRollOffset += orientation.roll;
        myOffSetData.gyroPitchOffset+= orientation.pitch_rate;
        myOffSetData.gyroRollOffset +=orientation.roll_rate;

        x++;
    }
    cMillis = millis();
    delay(10); 
      }
  if (x > 0) {
    myOffSetData.accelPitchOffset /= (x+0.0);
    myOffSetData.accelRollOffset /= (x+0.0);
    myOffSetData.gyroPitchOffset /= (x+0.0);
    myOffSetData.gyroRollOffset /= (x+0.0);
  } else {
    Serial.println("Error: No valid sensor data collected during calibration.");
  }
}

void filtering() {

  // Clipping
  lsm.setGyroRange(LSM6DS_GYRO_RANGE_2000_DPS); 
  lsm.setAccelRange(LSM6DS_ACCEL_RANGE_8_G); 

  // Data Rates - ODR (208Hz)
  lsm.setGyroDataRate(LSM6DS_RATE_208_HZ);
  lsm.setAccelDataRate(LSM6DS_RATE_208_HZ);

  // Accel LPF
  lsm.setAccelCompositeFilter(LSM6DS_CompositeFilter_LPF2, LSM6DS_CompositeFilter_ODR_DIV_100);

  // No setting for gyro filtering

}

void calc_cf_angle(float timeDelta) {
  // float timeDelta = loopTime(loopStartTime_2)/1000;
  // filtering(); // called in setupSensor() 
  // float pitch_calib = orientation.pitch - pitch_calib; quad_data_t ahrs_data;
  if (ahrs->getQuadOrientation(&orientation)) {  // Update the orientation data
    float calib_roll = orientation.roll - myOffSetData.accelRollOffset;
    float calib_roll_gyro = orientation.roll_rate - myOffSetData.gyroRollOffset;

    float calib_pitch = orientation.pitch - myOffSetData.accelPitchOffset;
    float calib_pitch_gyro = orientation.pitch_rate - myOffSetData.gyroPitchOffset;
    myCfAngles.cf_pitch = gain*(myCfAngles.cf_pitch + (calib_pitch_gyro *RAD_TO_DEG  * timeDelta/1000) 
                    +  (1-gain)*(calib_pitch));
    myCfAngles.cf_roll = gain * (myCfAngles.cf_roll + (calib_roll_gyro  *RAD_TO_DEG * timeDelta/1000)) 
                    + (1-gain) * calib_roll;

    // myCfAngles.cf_pitch = gain * (myCfAngles.cf_pitch + (orientation.pitch_rate * RAD_TO_DEG * timeDeltaTime)) 
    //                       + (1 - gain) * (orientation.pitch);

    // myCfAngles.cf_roll = gain * (myCfAngles.cf_roll + (orientation.roll_rate * RAD_TO_DEG * timeDeltaTime)) 
    //                      + (1 - gain) * (orientation.roll);
    myCfAngles.yaw_rate = orientation.yaw_rate;

    // Serial.println("2, -2, " + String(myCfAngles.yaw_rate));
    // myCfAngles.cf_pitch = (abs(myCfAngles.cf_pitch) < 1) ? 0 : myCfAngles.cf_pitch;
    // myCfAngles.cf_roll   =   (abs(myCfAngles.cf_roll) < 3) ? 0 : myCfAngles.cf_roll;
    // orientation.pitch_rate = (abs(orientation.pitch_rate) < 1) ? 0 : orientation.pitch_rate;
    // orientation.roll_rate   =   (abs(orientation.roll_rate) < 1) ? 0 : orientation.roll_rate;

  }

}
void print_pitch_roll() {
  if (ahrs->getQuadOrientation(&orientation)) {

    Serial.print(F("Raw Roll: "));
    Serial.println(orientation.roll);  

    Serial.print(F("Raw Roll Rate: "));
    Serial.println(orientation.roll_rate);

    Serial.print(F("Roll Offset: "));
    Serial.println(myOffSetData.accelRollOffset);  

    Serial.print(F("Pitch: "));
    Serial.println(orientation.pitch);
    Serial.print(F("Pitch Rate: "));
    Serial.println(orientation.pitch_rate);
    Serial.print(F("Pitch Offset: "));
    Serial.println(myOffSetData.accelPitchOffset);
    
    Serial.println(F("----------------------"));
  } else {
    // If the sensor is not giving valid data
    Serial.println("Error: Sensor data not available!");
  }
}
void graph_raw_pitch_roll() {
  if (ahrs->getQuadOrientation(&orientation)) {

    Serial.print(orientation.roll);           
    Serial.print(" ");                         
    Serial.print(myOffSetData.accelRollOffset);
    Serial.print(" ");
    Serial.print(orientation.pitch);         
    Serial.print(" ");
    Serial.println(myOffSetData.accelPitchOffset); 

  } else {
    Serial.println("Error: Sensor data not available!");
  }
}

void graph_cf_filters() { 
    // Serial.print(10);
    Serial.print("CF_PITCH:");
    Serial.print(myCfAngles.cf_pitch); 
    Serial.print(", ");
    Serial.print("PITCH_RATE_RAW:");
    Serial.print(orientation.pitch_rate);
    Serial.print(",");
    Serial.print("PITCH_RAW:");
    Serial.print(orientation.pitch); 
    Serial.print(", ");
    Serial.println();

}

void print_offset_data() { 
  // Serial.println(" offset " );
  // Serial.println(offSetData);/
  Serial.print("P" + String( myOffSetData.accelPitchOffset) + " ");
  Serial.print("R" + String( myOffSetData.accelRollOffset) + " ");
  Serial.print("PR" + String( myOffSetData.gyroPitchOffset) + " ");
  Serial.println("RR" + String( myOffSetData.gyroRollOffset) + " ");

}



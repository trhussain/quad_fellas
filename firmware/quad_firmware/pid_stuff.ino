struct quadPID {
  float p;
  float i;
  float d;
} myPID, myPID_pitch, myPID_roll, myPID_yaw;

void readPID() {


  switch (comHandler.myRemoteData.pid_axis) {
      case 0: 
        myPID_pitch.p = static_cast<float>(comHandler.myRemoteData.kp) / 100.0;  // do it this way because sending floats over radio is slower
        myPID_pitch.i = static_cast<float>(comHandler.myRemoteData.ki) / 100.0;
        myPID_pitch.d = static_cast<float>(comHandler.myRemoteData.kd) / 100.0;
      
       break;
      case 1: 
        myPID_roll.p = static_cast<float>(comHandler.myRemoteData.kp) / 100.0;  // do it this way because sending floats over radio is slower
        myPID_roll.i = static_cast<float>(comHandler.myRemoteData.ki) / 100.0;
        myPID_roll.d = static_cast<float>(comHandler.myRemoteData.kd) / 100.0;
      
      
      break;
      case 2: 
        myPID_yaw.p = static_cast<float>(comHandler.myRemoteData.kp) / 100.0;  // do it this way because sending floats over radio is slower
        myPID_yaw.i = static_cast<float>(comHandler.myRemoteData.ki) / 100.0;
        myPID_yaw.d = static_cast<float>(comHandler.myRemoteData.ki) / 100.0;
      
      break;
      default: break; // trim page
  } 
}

void pid_pitch_calc(bool resetI) {
  float pitch_error = myCfAngles.cf_pitch - comHandler.myRemoteData.pitch;

  static float iSum = 0;
  iSum += pitch_error * timeDelta/1000;

  if (resetI)
    iSum = 0;

  static float previousPitchError = 0;
  float derivative = (pitch_error - previousPitchError) / (timeDelta / 1000);
  previousPitchError = pitch_error;

  float pitch_p = 1.00; // 1.00
  float pitch_i = 0.49; // 0.49
  float pitch_d = 0.35; // 0.35

  // ----- FOR TUNING WITH REMOTE -----
  // readPID();
  // pitch_p = myPID_pitch.p * 1;
  // pitch_i = myPID_pitch.i * 1;
  // pitch_d = myPID_pitch.d* 1;

  float max_integral_pitch = 35.0;
  iSum = constrain(iSum, -max_integral_pitch / pitch_i,  max_integral_pitch / pitch_i);

  float pitchP = pitch_p * pitch_error;
  float pitchI = pitch_i * iSum; 
  float pitchD = pitch_d * derivative;

  int max = 50;
  pitchD = constrain(pitchD, -max, max);

  pidOutput.pitch = pitchP + pitchI + pitchD;
}

void yaw_pid_calc(bool resetI) {
  
  float adjust_yaw_rate = myCfAngles.yaw_rate * 15;
  float yaw_error_rate = adjust_yaw_rate - comHandler.myRemoteData.yaw * 2.5;

  static float iSum_yaw = 0;
  iSum_yaw += yaw_error_rate * timeDelta/1000;

  if (resetI)
    iSum_yaw = 0;

  // Derivative calculation
  static float prev_yaw_error = 0;
  float derivative_yaw = (adjust_yaw_rate - prev_yaw_error) / (timeDelta / 1000);
  prev_yaw_error = adjust_yaw_rate;


  float yaw_p = 1.43 * 2; // 1.43 * 2
  float yaw_i = 1.26 * 3; // 1.26 * 3 
  float yaw_d = 0.29; // 0.29

  // ----- FOR TUNING WITH REMOTE -----
  // readPID();
  // yaw_p = myPID_yaw.p * 2;
  // yaw_i = myPID_yaw.i * 3;
  // yaw_d = myPID_yaw.d * 1;

  int max_integral_yaw = 150;

  iSum_yaw = constrain(iSum_yaw, -max_integral_yaw / yaw_i,  max_integral_yaw / yaw_i);

  float yawP = yaw_p * yaw_error_rate; 
  float yawI = yaw_i * iSum_yaw; 
  float yawD = yaw_d * derivative_yaw; 

  
  int maxD = 100;
  yawD = constrain(yawD, -maxD, maxD);

  pidOutput.yaw = yawP + yawI + yawD;

}

void roll_pid_calc(bool resetI) {
  float roll_error = myCfAngles.cf_roll - comHandler.myRemoteData.roll;

  static float iSum = 0;
  iSum += roll_error * timeDelta/1000;
  if (resetI)
    iSum = 0;

  static float previousrollError = 0;
  float derivative = (roll_error - previousrollError) / (timeDelta / 1000);
  previousrollError = roll_error;

  float roll_p = 1.25; // 1.25
  float roll_i = 0.19; // 0.19
  float roll_d = 0.45; // 0.45

  // ----- FOR TUNING WITH REMOTE -----
  readPID();
  roll_p = myPID_roll.p * 1;
  roll_i = myPID_roll.i * 1;
  roll_d = myPID_roll.d * 1;

  float max_integral_roll = 40.0;
  iSum = constrain(iSum, -max_integral_roll / roll_i,  max_integral_roll / roll_i);

  float rollP = roll_p * roll_error;
  float rollI = roll_i * iSum; 
  float rollD = roll_d * derivative;

  int maxD = 75;
  rollD = constrain(rollD, -maxD, maxD);

  pidOutput.roll = rollP + rollI + rollD - 20;
  // EVERY_N_MILLIS(50) {
  //   Serial.println(String(rollP) + " " + String(rollI) + " " +  String(rollD));
  // }
}

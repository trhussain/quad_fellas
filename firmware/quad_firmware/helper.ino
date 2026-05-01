const int hBat = 865;
const int lBat = 677;
int batPerc = 0;

void simplemotThrottle() {
  Serial.println("T: " + String(comHandler.myRemoteData.throttle) + " ");
  analogWrite(motors[0], comHandler.myRemoteData.pitch);
  analogWrite(motors[1], comHandler.myRemoteData.pitch);

  analogWrite(motors[2], comHandler.myRemoteData.throttle);
  analogWrite(motors[3], comHandler.myRemoteData.throttle);

}

void mot_setup() {
  pinMode(motors[0], OUTPUT);
  pinMode(motors[1], OUTPUT);
  pinMode(motors[2], OUTPUT);
  pinMode(motors[3], OUTPUT);
}

void led_setup() {
  pinMode(leds[0], OUTPUT);
  pinMode(leds[1], OUTPUT);
  pinMode(leds[2], OUTPUT);
  pinMode(leds[3], OUTPUT);
  pinMode(leds[4], OUTPUT);
}

void led_arm() {
  for (int j = 0; j < numLeds; j++) {
    digitalWrite(leds[j], HIGH);
  }
}

void led_low() {
  for (int j = 0; j < numLeds; j++) {
    digitalWrite(leds[j], LOW);
  }
}

void blinkLEDs(int delayTime, int blinkCount) {
  for (int i = 0; i < blinkCount; i++) {
    for (int j = 0; j < 5; j++) {
      digitalWrite(leds[j], HIGH);
    }
    delay(delayTime);
    
    for (int j = 0; j < 5; j++) {
      digitalWrite(leds[j], LOW);
    }
    delay(delayTime);
  }
}

void disarmMotors() {
  digitalWrite(PRETTY_LEDS, LOW);
  analogWrite(motors[0], 0);  // Disarm motors
  analogWrite(motors[1], 0);  // Disarm motors
  analogWrite(motors[2], 0);  // Disarm motors
  analogWrite(motors[3], 0);  // Disarm motors
}

int getBatVolt() {
  batPerc = map(analogRead(BATTERY_SENSE_PIN), lBat, hBat, 0, 100);
  batPerc = constrain(batPerc, 0, 100);
  // Serial.println(batPerc);
  return batPerc;

}

void printBatVolt() {
  // Serial.print("before conversion " + String(analogRead(BATTERY_SENSE_PIN)) + " - > ") ;
  batPerc = map(analogRead(BATTERY_SENSE_PIN), lBat, hBat, 0, 100);
  
  batPerc = constrain(batPerc, 0, 100);
  // return batPerc;

}


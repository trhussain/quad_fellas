// Motor pin definitions are when facing the battery connector 
#define BL_mot 5
#define BR_mot 8
#define FL_mot 4
#define FR_mot 3


#define LED1 16
#define LED2 17
#define LED3 18
#define LED4 36

#define PRETTY_LEDS 34


int motors[4] = {BL_mot, BR_mot, FL_mot, FR_mot};

int leds[5] = {LED1, LED2, LED3, LED4, PRETTY_LEDS};

int numLeds = 4; 
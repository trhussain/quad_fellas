#ifndef TRIM_H
#define TRIM_H

struct trimmStick {
    int pitch = 0;
    int roll = 0;
    int yaw = 0;
};

extern trimmStick myTrim;  // Declare myTrim as an external variable


#endif

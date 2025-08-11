#include <iostream>
#include <cstdlib> // برای rand()
#include <ctime>   // برای time()
#include <Arduino.h>

#define X1_PIN 6
#define Y1_PIN 7
#define Z1_PIN 8

#define X2_PIN 9
#define Y2_PIN 10
#define Z2_PIN 11


typedef struct {
    float x;
    float y;
    float z;
} Accelation;


class SimADC {
private:
    const float VREF = 3.3;
    const float SENSITIVITY = 0.300;  
    const float G_CONST = 9.80665;    
    const float BIAS_VOLT = 2.09;   

public:

    Accelation read() {
        int raw_x1 = analogRead(X1_PIN);
        int raw_y1 = analogRead(Y1_PIN);
        int raw_z1 = analogRead(Z1_PIN);

        float volt_x1 = (raw_x1 * VREF) / 4095.0;
        float volt_y1 = (raw_y1 * VREF) / 4095.0;
        float volt_z1 = (raw_z1 * VREF) / 4095.0;

        float ax1_ms2 = ((volt_x1 - BIAS_VOLT) / SENSITIVITY) * G_CONST * 11 / 15;
        float ay1_ms2 = ((volt_y1 - BIAS_VOLT) / SENSITIVITY) * G_CONST / 1.5;
        float az1_ms2 = ((volt_z1 - BIAS_VOLT) / SENSITIVITY) * G_CONST / 1.5;


        return Accelation{ax1_ms2, ay1_ms2, az1_ms2};
    }
};


class SimADC2 {
private:
    const float VREF = 3.3;
    const float SENSITIVITY = 0.300;  
    const float G_CONST = 9.80665;    
    const float BIAS_VOLT = 2.09;   

public:

    Accelation read() {
        int raw_x2 = analogRead(X2_PIN);
        int raw_y2 = analogRead(Y2_PIN);
        int raw_z2 = analogRead(Z2_PIN);


        float volt_x2 = (raw_x2 * VREF) / 4095.0;
        float volt_y2 = (raw_y2 * VREF) / 4095.0;
        float volt_z2 = (raw_z2 * 2 * VREF) / 4095.0;

        float ax2_ms2 = ((volt_x2 - BIAS_VOLT) / SENSITIVITY) * G_CONST * 11 / 15;
        float ay2_ms2 = ((volt_y2 - BIAS_VOLT) / SENSITIVITY) * G_CONST / 1.5;
        float az2_ms2 = ((volt_z2 - BIAS_VOLT) / SENSITIVITY) * G_CONST / 1.5;


        return Accelation{ax2_ms2, ay2_ms2, az2_ms2};
    }
};

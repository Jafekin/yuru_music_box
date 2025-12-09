// PCA9685-Arduino Simple Example

#include "PCA9685.h"

PCA9685 pwmController = PCA9685(B000111);                  // Library using default B000000 (A5-A0) i2c address, and default Wire @400kHz

void setup() {
    Serial.begin(115200);               // Begin Serial and Wire interfaces
    Wire.begin();

    pwmController.resetDevices();       // Resets all PCA9685 devices on i2c line

    pwmController.init();               // Initializes module using default totem-pole driver mode, and default disabled phase balancer

    pwmController.setPWMFrequency(100); // Set PWM freq to 100Hz (default is 200Hz, supports 24Hz to 1526Hz)


}

void loop() {
    for (int i = 0; i < 16; i++) {
        pwmController.setChannelPWM(i, 128 << 4); // Set PWM to 128/255, shifted into 4096-land
        Serial.println(pwmController.getChannelPWM(i)); // Should output 2048, which is 128 << 4
        delay(1000);
        pwmController.setChannelOff(i);
    }
}

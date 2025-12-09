#include <Arduino.h>
#line 1 "C:\\Users\\陈佳辉\\Desktop\\Sony\\Sony_Car\\Motor\\Motor.ino"
/*
 * @Author        陈佳辉 1946847867@qq.com
 * @Date          2024-03-12 15:30:16
 * @LastEditTime  2024-03-13 14:41:10
 * @Description   电机demo
 *
 */
#include "PCA9685.h"
#include "Motor.hh"

#define SELECT 0
#define LEFT 1
#define RIGHT 2
#define UP 3
#define DOWN 4
#define NONE 5

PCA9685 pwmController(B000111);
Motor motorCtrl(1, 0, 3, 2, 5, 4, 7, 6);

void setup()
{
    Serial.begin(115200);
    Wire.begin();

    pwmController.resetDevices();
    pwmController.init();
    pwmController.setPWMFrequency(500);
}

void loop()
{
    int btnValue = read_LCD_buttons();

    if (btnValue == UP)
    {
        motorCtrl.MotorForward(4095);
    }
    else if (btnValue == DOWN)
    {
        motorCtrl.MotorBackward(4095);
    }
    else if (btnValue == LEFT)
    {
        motorCtrl.MotorTurn(0, 90);
    }
    else if (btnValue == RIGHT)
    {
        motorCtrl.MotorTurn(1, 30);
    }
    else if (btnValue == SELECT)
    {
        motorCtrl.MotorOff();
    }

    Serial.println(btnValue);
}

int read_LCD_buttons()
{
    int adcData = analogRead(0);
    if (adcData < 50)
        return UP;
    else if (adcData < 350)
        return RIGHT;
    else if (adcData < 450)
        return SELECT;
    else if (adcData < 500)
        return DOWN;
    else if (adcData < 550)
        return LEFT;
    else
        return NONE;
}

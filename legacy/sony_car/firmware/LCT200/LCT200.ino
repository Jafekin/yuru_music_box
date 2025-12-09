#include <Wire.h>

#define LCT200_I2C_ADDR 0x03  // LCT200的I2C地址，按照实际情况修改

#define I2C_MASTER_ADDR \
    0x15  // 主控MCU的I2C地址，按照实际情况修改#define I2C_MASTER_ADDR

#define DATA_LENGTH 32
#define I2C_MAX_BUFFER_LENGTH 32

bool signal0_status = false;  // 用于判断串口0数据接收完毕，信号刚刚拉低
bool signal1_status = false;  // 用于判断串口1数据接收完毕，信号刚刚拉低
uint8_t data_buf[DATA_LENGTH] = {0};

LCT200 lct;


void setup() {
    Wire.begin();
    Wire.setClock(TWI_FREQ_100KHZ);
    lct.begin(Wire);
    Serial.begin(115200);
    Serial.println("Begin to initialize...");

    uint8_t u8_LCT200_setting_array[11] = {
        0xFB,  // 数据头
        0x08,  // 数据长度
        0x00,  // 指令ID：设置运行参数
        0x07,  // 设置串口0波特率115200bps
        0x07,  // 设置串口1波特率115200bps
        0x02,  // 设置I2C发送频率100kHz
        0x00,  // 设置工作模式为I2C转串口模式
        0x01,  // 设置通过I2C与主控MUC通讯模式为查询模式
        I2C_MASTER_ADDR,  // 设置I2C预设通讯的主机MCU地址为 0x15
        0x00,             // 设置I2C强制通讯模式为关闭
        0xBF              // 数据尾
    };

    pinMode(5, OUTPUT);
    pinMode(4, OUTPUT);
    digitalWrite(5, HIGH);
    digitalWrite(4, HIGH);
    delay(100);

    digitalWrite(5, LOW);
    delay(300);
    lct200_WriteConfig(LCT200_I2C_ADDR, u8_LCT200_setting_array);

    delay(100);
    Serial.println(lct200_readConfig(LCT200_I2C_ADDR, data_buf, 1000));
    Serial.printf("REG:");
    for (int i = 0; i < 11; i++) {
        Serial.printf(" %02x ", data_buf[i]);
    }
    Serial.println();
    digitalWrite(5, HIGH);
    data_clean(data_buf, DATA_LENGTH);

    pinMode(5, INPUT_PULLUP);
    pinMode(4, INPUT_PULLUP);

    Serial.println("finished...");
}

void loop() {
    uint16_t serial_cnt = 0;
    if (digitalRead(5) == LOW) {
        if (signal0_status == 0) {
            signal0_status = true;

            serial_cnt = lct200_Read(LCT200_I2C_ADDR, 0, 16, data_buf, 1000);
            if (serial_cnt == -1) {
                Serial.println("Can't get the LCT200 Serial 0 Data");
            } else {
                Serial.printf("Count_Num:%d\n", data_buf[0]);
                Serial.printf("Serial0:%s", data_buf);
                data_clean(data_buf, DATA_LENGTH);
            }
        }
    } else {
        signal0_status = 0;
    }

    if (digitalRead(4) == LOW) {
        if (signal1_status == 0) {
            signal1_status = true;

            serial_cnt = lct200_Read(LCT200_I2C_ADDR, 1, 16, data_buf, 1000);
            if (serial_cnt == -1) {
                Serial.println("Can't get the LCT200 Serial 1 Data");
            } else {
                Serial.printf("Count_Num:%d\n", data_buf[0]);
                Serial.printf("Serial1:%s", data_buf);
                data_clean(data_buf, DATA_LENGTH);
            }
        }
    } else {
        signal1_status = 0;
    }
}

void lct200_WriteConfig(uint8_t devAddr, uint8_t config[11]) {
    Wire.beginTransmission(devAddr);
    for (int i = 0; i < 11; i++) {
        Wire.write(config[i]);
    }
    Wire.endTransmission();
}

int8_t lct200_readConfig(uint8_t devAddr, uint8_t data[11], uint16_t timeout) {
    uint8_t count = 0;
    uint32_t t1 = millis();

    Wire.beginTransmission(devAddr);
    Wire.write(0x10);
    Wire.endTransmission();
    Wire.requestFrom((uint8_t)devAddr, 11);
    for (; Wire.available() && (timeout == 0 || millis() - t1 < timeout); count++) {
        data[count] = Wire.read();
    }
    // check for timeout
    if (timeout > 0 && millis() - t1 >= timeout && count < 11) count = -1; // timeout
    return count;
}

int8_t lct200_Read(uint8_t devAddr, uint8_t uart, uint8_t length, uint8_t *data, uint16_t timeout){
    uint8_t count = 0;
    uint32_t t1 = millis();
    delay(20);
    for (int k = 0; k < length; k += min((int)length, I2C_MAX_BUFFER_LENGTH)) {
        Wire.beginTransmission(devAddr);
        Wire.write(uart);
        Wire.endTransmission();
        Wire.requestFrom((uint8_t)devAddr, (uint8_t)min((int)length - k, I2C_MAX_BUFFER_LENGTH));
        for (; Wire.available() && (timeout == 0 || millis() - t1 < timeout); count++) {
            data[count] = Wire.read();
        }
    }
    // check for timeout
    if (timeout > 0 && millis() - t1 >= timeout && count < 11) count = -1; // timeout
    return count;
}


void data_clean(uint8_t *data, uint8_t length) {
    for (int i = 0; i < length; i++) {
        data[i] = 0x00;
    }
}

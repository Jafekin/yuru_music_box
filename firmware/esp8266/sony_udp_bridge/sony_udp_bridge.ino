/* This example utilises softAP ability of the shield.
 *
 * You can configure softAP settings with function below
 * wifi.softAP(ssid, password, channel id, encryption)
 *
 * by default channel id = 1, encryption = WPA_WPA2_PSK
 *
 * Encryption option:
 * OPEN - 0
 * WPA_PSK - 2
 * WPA2_PSK - 3
 * WPA_WPA2_PSK - 4
 *
 */
#include <SDSink.h>
#include <CytronWiFiShield.h>
#include <SoftwareSerial.h>
#include <string.h>

const char ssid[] = "espWiFi";    //  your network SSID (name)
const char pass[] = "128215781";  // your network password

enum direct {
    nothing = 0,
    left,
    right,
    down
};

const SDSink::Item table[30] = {
    {59, "g.mp3"},
    // {60, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_A4_mf.wav"},
    {61, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_A6_mf.wav"},
    {62, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_B3_mf.wav"},
    {63, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_B5_mf.wav"},
    {64, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_C3_mf.wav"},
    {65, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_C5_mf.wav"}, 
    {66, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_D2_mf.wav"}, 
    {67, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_D4_mf.wav"}, 
    {68, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_D6_mf.wav"},  
    {69, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_E3_mf.wav"},
    {70, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_E5_mf.wav"},  
    {71, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_F2_mf.wav"},
    {72, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_F4_mf.wav"},
    {73, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_F6_mf.wav"},
    {74, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_G3_mf.wav"},
    {75, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_G5_mf.wav"},
    {76, "Virtual-Playing-Orchestra3/libs/VSCO2-CE/Strings/Harp/KSHarp_D7_mf.wav"},

    {77, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-c3-PB.wav"},
    {78, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-d#3-PB.wav"},
    {79, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-f#3-PB.wav"},
    {80, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-a3-PB.wav"},
    {81, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-c4-PB.wav"},
    {82, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-d#4-PB.wav"},
    {83, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-f#4-PB.wav"},
    {84, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-a4-PB.wav"},
    {85, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-c5-PB.wav"},
    {86, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-d#5-PB.wav"},
    {87, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-f#5-PB.wav"},
    {88, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-a5-PB.wav"},
    {89, "Virtual-Playing-Orchestra3/libs/SSO/Samples/Violas/violas-piz-rr1-c6-PB.wav"},
};
SDSink inst(table, 30);

void setup() {
    Serial.begin(115200);  // initialize serial communication
    pinMode(13, OUTPUT);   // set the LED pin mode

    // check for the presence of the shield:
    if (!wifi.begin(2, 3)) {
        Serial.println("wifi shield not present");
        while (true)
            ;  // don't continue
    }

    String fv = wifi.firmwareVersion();
    Serial.println(fv);

    // attempt to enable esp hotspot
    wifi.setMode(WIFI_AP);
    Serial.print("MODE:");
    Serial.println(wifi.getMode());
    if (!wifi.softAP(ssid, pass, 11, 4)) Serial.println("Setting softAP failed");
    Serial.println(wifi.softAPIP());

    wifi.setMux(0);
    bool ack = false;
    do
    {
        ack = wifi.udpConnect("192.168.4.2", 1234, 1234);
        Serial.println("UDP Connect failed");
        delay(1000);
    } while (!ack);

    // if (!wifi.configureTCPServer(1, 1234)){
    //     Serial.println("TCP Server set up failed");
    //     while (true);
    // }

    Serial.println("Conect UDP Server successfully");
    // Serial.println("Conect TCP Server successfully");

      if (!inst.begin()) {
      Serial.println("ERROR: init error.");
      while (true) {
          delay(1000);
      }
    }

    Serial.println("Ready to play ButtonDrum");
}

void loop() {
    char buf[256]={0};

    if (wifi.available()){
        
        for (int i = 0; i < 256 && wifi.available(); i++) {
            buf[i] = wifi.read();
            delay(10);
        }
        
        Serial.print(buf);

            int note=0;
    switch(buf[28]){
        case('0'):inst.sendNoteOff(note, DEFAULT_VELOCITY, DEFAULT_CHANNEL);break;
        case('1'):inst.sendNoteOn(77, DEFAULT_VELOCITY, DEFAULT_CHANNEL);note=77;break;
        case('2'):inst.sendNoteOn(78, DEFAULT_VELOCITY, DEFAULT_CHANNEL);note=78;break;
        case('3'):inst.sendNoteOn(79, DEFAULT_VELOCITY, DEFAULT_CHANNEL);note=79;break;
    }
    Serial.print(buf[28]);

    }


    inst.update();
    
}

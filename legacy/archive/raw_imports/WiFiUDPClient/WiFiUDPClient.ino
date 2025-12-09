/*
 *  This sketch sends random data over UDP on a ESP32 device
 *
 */
#include <WiFi.h>
#include <WiFiUdp.h>

// WiFi network name and password:
const char * networkName = "espWiFi";
const char * networkPswd = "128215781";

//IP address to send UDP data to:
// either use the ip address of the server or 
// a network broadcast address
const char * udpAddress = "192.168.4.1";
const int udpPort = 1234;

//Are we currently connected?
boolean connected = false;

//The udp library class
WiFiUDP udp;

void setup(){
  // Initilize hardware serial:
  // Serial.begin(115200);
  Serial.println("111");
  Serial1.begin(9600, SERIAL_8N1, 4, 5);
  Serial1.println("are there anyone here?");
  //Connect to the WiFi network
  connectToWiFi(networkName, networkPswd);
}

void loop(){
  // Serial.println("222");
  if (Serial1.available()){
    uint8_t data;
    Serial1.readBytes(&data, 1);

    Serial.println(data);
    Serial1.println("Get your message");
    
    udp.beginPacket(udpAddress,udpPort);
    udp.printf("%c", data);
    udp.endPacket();
  }
  // delay(10);
   Serial.println("333");
}

void connectToWiFi(const char * ssid, const char * pwd){
  Serial.println("Connecting to WiFi network: " + String(ssid));

  // delete old config
  WiFi.disconnect(true);
  //register event handler
  WiFi.onEvent(WiFiEvent);
  
  //Initiate connection
  WiFi.begin(ssid, pwd);

  Serial.println("Waiting for WIFI connection...");
}

//wifi event handler
void WiFiEvent(WiFiEvent_t event){
    switch(event) {
      case ARDUINO_EVENT_WIFI_STA_GOT_IP:
          //When connected set 
          Serial.print("WiFi connected! IP address: ");
          Serial.println(WiFi.localIP());  
          //initializes the UDP state
          //This initializes the transfer buffer
          udp.begin(WiFi.localIP(),udpPort);
          connected = true;
          break;
      case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
          Serial.println("WiFi lost connection");
          connected = false;
          break;
      default: break;
    }
}

#include "CytronWiFiShield.h"
#include "CytronWiFiMQTT.h"
#include <string.h>

bool ESP8266MQTT::begin() {
    return true;
}

bool ESP8266MQTT::setAuthn(mqtt_scheme scheme, const char * client_id, const char * username, const char * pwd) {
    uint16_t str_length = strlen(client_id) + strlen(username) + strlen(ESP8266_MQTT_SET_USER) + 3;
    char command[256] = "";
    if (str_length > (256 - 7 - 4 - 4 * 2)) return false; // if the length of the AT command is over 256 characters, then it will fail to set the configuration.

    sprintf(command, "%s=0,%d,\"%s\",\"%s\",\"%s\",0,0,\"\"", ESP8266_MQTT_SET_USER, scheme, client_id, username, pwd);
    sendCommand(command);

	return (readForResponses(RESPONSE_OK, RESPONSE_FAIL, WIFI_CONNECT_TIMEOUT) > 0 ? true : false );
}

bool ESP8266MQTT::connectBroker(const char * host, uint16_t port, bool reconnect) {
    char command[256] = "";
    sprintf(command, "%s=0,\"%s\",%d,%d", ESP8266_MQTT_CONNECT, host, port, reconnect);
    sendCommand(command);

	return (readForResponses(RESPONSE_OK, RESPONSE_FAIL, WIFI_CONNECT_TIMEOUT) > 0 ? true : false );
}

bool ESP8266MQTT::disconnectBroker() {
    char command[15] = "";
    sprintf(command, "%s=0", ESP8266_MQTT_DISCONNECT);
    sendCommand(command);

	return (readForResponses(RESPONSE_OK, RESPONSE_FAIL, WIFI_CONNECT_TIMEOUT) > 0 ? true : false );
}

bool ESP8266MQTT::subscribeTopic(const char * topic, mqtt_qos qos) {
    char command[256] = "";
    sprintf(command, "%s=0,\"%s\",%d", ESP8266_MQTT_SUB, topic, qos);
    sendCommand(command);

	return (readForResponses(RESPONSE_OK, RESPONSE_FAIL, WIFI_CONNECT_TIMEOUT) > 0 ? true : false );
}

bool ESP8266MQTT::unsubscribeTopic(const char * topic) {
    char command[256] = "";
    sprintf(command, "%s=0,\"%s\",%d", ESP8266_MQTT_UNSUB, topic);
    sendCommand(command);

	return (readForResponses(RESPONSE_OK, RESPONSE_FAIL, WIFI_CONNECT_TIMEOUT) > 0 ? true : false );
}

bool ESP8266MQTT::publish(const char * message, const char * topic, mqtt_qos qos, bool retain) {
    char command[256] = "";
    sprintf(command, "%s=0,\"%s\",\"%s\",%d,%d", ESP8266_MQTT_PUB, topic, message, qos, retain);
    sendCommand(command);

	return (readForResponses(RESPONSE_OK, RESPONSE_FAIL, WIFI_CONNECT_TIMEOUT) > 0 ? true : false );
}

void ESP8266MQTT::sendCommand(char * cmd, uint8_t type, const char * params)
{
	return wifi.sendCommand((const char *) cmd, type, params);
}

int16_t ESP8266MQTT::readForResponses(const char * pass, const char * fail, unsigned int timeout)
{
	return wifi.readForResponses(pass, fail, timeout);
}

int ESP8266MQTT::available(){
    return wifi.available();
}
int ESP8266MQTT::read() {
    return wifi.read();
}
int ESP8266MQTT::peek() {
    return wifi.peek();
}
void ESP8266MQTT::flush() {
    return wifi.flush();
}

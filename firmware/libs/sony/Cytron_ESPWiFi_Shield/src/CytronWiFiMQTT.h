#ifndef _CYTRONWIFIMQTT_H_
#define _CYTRONWIFIMQTT_H_

#include "util/ESP8266_AT.h"

typedef enum mqtt_scheme {
    MQTT_TCP = 1,
    MQTT_TLS, // no certificate verify
    MQTT_TLS_SEVER, // no certificate verify
    MQTT_TLS_CLIENT, // provide client certificate
    MQTT_TLS_SEVER_CLIENT, // verify server certificate and provide client certificate
    MQTT_WebSocket_TCP, // based on TCP
    MQTT_WebSOcket_TLS, // based on TLS, no certificate verify
    MQTT_WebSocket_SEVER, // based on TLS, verify server certificate
    MQTT_WebSocket_CLIENT, // based on TLS, provide client certificate
    MQTT_WebSocket_SEVER_CLIENT // based on TLS, verify server certificate and provide client certificate
};

typedef enum mqtt_qos {
    QOS_MostOne = 0, // send messages at most one time, even though they may lose themselves
    QOS_LeastOne, // send message at least one time
    QOS_OnlyOne // send message only one time
};

class ESP8266MQTT
{
private:
	void sendCommand(char * cmd, uint8_t type = 2, const char * params = NULL);
	int16_t readForResponses(const char * pass, const char * fail, unsigned int timeout);
public:
    bool begin();
    bool setAuthn(mqtt_scheme scheme, const char * client_id, const char * username, const char * pwd);
    bool connectBroker(const char * host, uint16_t port, bool reconnect);
    bool disconnectBroker();
    bool subscribeTopic(const char * topic, mqtt_qos qos);
    bool unsubscribeTopic(const char * topic);
    bool publish(const char * message, const char * topic,mqtt_qos qos , bool retain);

    int available();
	int read();
	int peek();
	void flush();
};

#endif
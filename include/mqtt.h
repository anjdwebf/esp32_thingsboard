#ifndef MQTT_H__
#define MQTT_H__

#include <Arduino.h>
#include <PubSubClient.h>  
#include "WiFi.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>

#define led_pin   2

void mqtt_init();
void mqtt_connect();
void mqtt_callback(char* topic, byte* payload, unsigned int length);
void mqtt_send_telemetry();
void mqtt_send_attributes(String attribute);
void mqtt_debug();
void testRawMQTTProtocol();

#endif

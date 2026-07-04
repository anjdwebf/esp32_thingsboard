#ifndef MYSERIAL_H__
#define MYSERIAL_H__

#include <Arduino.h>
#include <ArduinoJson.h>
#include "mqtt.h"

void serial1_interrupt();
void handle_data1();
void serial_interrupt();
void handle_data();

#endif

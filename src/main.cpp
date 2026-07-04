#include <Arduino.h>
#include "mywifi.h"
#include "mqtt.h"
#include "OLED.h"
#include "myserial.h"

extern PubSubClient client;

int tur;
float ph;
float temp;
int ss;

uint8_t shuiben1_state;
uint8_t shuiben2_state;
uint8_t yangben_state;
uint8_t light_state;

extern bool newdata1;
extern String serial1data;
extern bool newdata;

void setup() 
{
  Serial.begin(9600);
  Serial1.begin(9600, SERIAL_8N1, 18, 17);
  Serial1.onReceive(serial1_interrupt);
  Serial.onReceive(serial_interrupt);
  // OLED_Init();
  wifi_connect();
  mqtt_init();
}

void loop() 
{
  mqtt_connect();
  client.loop();   // 处理MQTT消息

  if (newdata1 == true) 
  {
    newdata1 = false;
    handle_data1();
  }
  if (newdata == true) 
  {
    newdata = false;
    handle_data();
  }
}
  


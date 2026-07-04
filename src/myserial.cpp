#include "myserial.h"

bool newdata1 = false;
String serial1data = "";
bool newdata = false;
String serialdata = "";

extern int tur;
extern float ph;
extern float temp;
extern int ss;

void serial1_interrupt() 
{
    newdata1 = true;
    serial1data = Serial1.readStringUntil('\n');
}

void handle_data1()
{
    printf("收到stm32: %s\n", serial1data.c_str());

    // 创建JSON文档
    JsonDocument doc;
    
    // 解析JSON
    DeserializationError error = deserializeJson(doc, serial1data);
    if (error) 
    {
        Serial.print("stm32数据JSON解析失败: ");
        Serial.println(error.c_str());
    }
    
    // 提取数据并赋值给全局变量
    if(!doc["tem"].isNull())
    {
        temp = doc["tem"];
    }
    if(!doc["tur"].isNull())
    {
        tur = doc["tur"];
    }
    if(!doc["ph"].isNull())
    {
        ph = doc["ph"];
    }
    if(!doc["ss"].isNull())
    {
        ss = doc["ss"];
    }

    mqtt_send_telemetry();
}

void serial_interrupt()
{
    newdata = true;
    serialdata = Serial.readStringUntil('\n');
}

void handle_data()
{
    // 解析 JSON
    JsonDocument doc; 
    DeserializationError error = deserializeJson(doc, serialdata);
    if (error) 
    {
        Serial.print("JSON解析失败: ");
        Serial.println(error.c_str());
        return;
    }
    
    if (!doc["light"].isNull())
    {
        bool light_status = doc["light"];
        if (light_status) 
        {
            Serial1.println("light:1");
        } 
        else if (!light_status) 
        {
            Serial1.println("light:0");
        }
    }
    if (!doc["water_pump1"].isNull())
    {
        bool water_pump1_status = doc["water_pump1"];
        if (water_pump1_status) 
        {
            Serial1.println("water_pump1:1");
        } 
        else if (!water_pump1_status) 
        {
            Serial1.println("water_pump1:0");
        }
    }
    if (!doc["water_pump2"].isNull())
    {
        bool water_pump2_status = doc["water_pump2"];
        if (water_pump2_status) 
        {
            Serial1.println("water_pump2:1");
        } 
        else if (!water_pump2_status) 
        {
            Serial1.println("water_pump2:0");
        }
    }
    if (!doc["oxygen_pump"].isNull())
    {
        bool oxygen_pump_status = doc["oxygen_pump"];
        if (oxygen_pump_status) 
        {
            Serial1.println("oxygen_pump:1");
        } 
        else if (!oxygen_pump_status) 
        {
            Serial1.println("oxygen_pump:0");
        }
    }
}

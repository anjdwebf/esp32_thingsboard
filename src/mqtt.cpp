#include "mqtt.h"

WiFiClient espClient;                // 创建WiFi客户端对象
PubSubClient client(espClient);      // 创建MQTT客户端对象

extern float temp;
extern int tur;
extern float ph;
extern int ss;

extern uint8_t shuiben1_state;
extern uint8_t shuiben2_state;
extern uint8_t yangben_state;
extern uint8_t light_state;

// ThingsBoard配置
// const char* TB_SERVER = "broker.emqx.io";
// const char* TB_SERVER = "192.168.51.120";   //ipconfig -> IPv4地址
char* TB_SERVER;
const int TB_PORT = 1883;
const char* TB_TOKEN = "frogtank";

void mqtt_init()
{
    // 设置MQTT服务器和回调函数
    client.setServer(TB_SERVER, TB_PORT);
    client.setCallback(mqtt_callback);
    client.setKeepAlive(60);
    client.setSocketTimeout(30);
}

void mqtt_connect() 
{
    while (!client.connected()) 
    {
        Serial.println("正在尝试MQTT连接...");
        String clientId = "ESP32Client-" + String(random(0xffff), HEX);
        
        // 尝试连接
        if (client.connect(clientId.c_str(), TB_TOKEN, "")) 
        {
            Serial.println("已连接到MQTT服务器");
            
            // 订阅主题
            client.subscribe("v1/devices/me/attributes");
            Serial.println("已订阅主题: v1/devices/me/attributes");
        } 
        else 
        {
            Serial.print("连接失败, 错误码=");
            Serial.print(client.state());
            mqtt_debug();
            Serial.println("，5秒后重试");
            delay(5000);
        }
    }
}

void mqtt_callback(char* topic, byte* payload, unsigned int length) 
{
    String message;
    for (int i = 0; i < length; i++) 
    {
        message += (char)payload[i];
    }
    
    // 判断主题
    if (String(topic) == "v1/devices/me/attributes") 
    {
        Serial.print("回调message: ");
        Serial.println(message);
        // 解析 JSON
        JsonDocument doc; 
        DeserializationError error = deserializeJson(doc, message);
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
}

void mqtt_send_telemetry()
{
    // 创建 JSON 文档
    JsonDocument doc;
    doc["tem"] = temp;
    doc["tur"] = tur;
    doc["ph"] = ph;
    doc["ss"] = ss;
    
    // 序列化为字符串
    String jsonStr;
    serializeJson(doc, jsonStr);
    
    // 发布 JSON 消息
    client.publish("v1/devices/me/telemetry", jsonStr.c_str());
    
    Serial.print("发布telemetry: ");
    Serial.println(jsonStr);
}

void mqtt_send_attributes(String attribute)
{
    // 创建 JSON 文档
    JsonDocument doc;
    if(attribute == "water_pump1")
    {
        doc["water_pump1"] = shuiben1_state;
    }
    else if(attribute == "water_pump2")
    {
        doc["water_pump2"] = shuiben2_state;
    }
    else if(attribute == "oxygen_pump")
    {
        doc["oxygen_pump"] = yangben_state;
    }
    else
    {
        doc["light"] = light_state;
    }

    // 序列化为字符串
    String jsonStr;
    serializeJson(doc, jsonStr);
    
    // 发布 JSON 消息
    client.publish("v1/devices/me/attributes", jsonStr.c_str());
    
    Serial.print("发布attributes: ");
    Serial.println(jsonStr);
}

void mqtt_debug()
{
    Serial.println("=== 详细网络诊断 ===");
    
    // WiFi状态
    Serial.print("WiFi状态: ");
    switch(WiFi.status()) {
        case WL_CONNECTED: Serial.println("已连接"); break;
        case WL_NO_SHIELD: Serial.println("无WiFi模块"); break;
        case WL_IDLE_STATUS: Serial.println("空闲"); break;
        case WL_NO_SSID_AVAIL: Serial.println("SSID不可用"); break;
        case WL_SCAN_COMPLETED: Serial.println("扫描完成"); break;
        case WL_CONNECT_FAILED: Serial.println("连接失败"); break;
        case WL_CONNECTION_LOST: Serial.println("连接丢失"); break;
        case WL_DISCONNECTED: Serial.println("未连接"); break;
        default: Serial.println("未知状态"); break;
    }
    
    // 完整网络信息
    Serial.print("ESP32 IP: "); Serial.println(WiFi.localIP());
    Serial.print("网关: "); Serial.println(WiFi.gatewayIP());
    Serial.print("子网掩码: "); Serial.println(WiFi.subnetMask());
    Serial.print("DNS: "); Serial.println(WiFi.dnsIP());
    Serial.print("信号强度: "); Serial.print(WiFi.RSSI()); Serial.println(" dBm");
    
    // 测试基础连接
    WiFiClient testClient;
    
    Serial.print("测试到百度(验证互联网)...");
    if(testClient.connect("www.baidu.com", 80)) {
        Serial.println("成功");
        testClient.stop();
    } else {
        Serial.println("失败");
    }
    
    Serial.print("测试到ThingsBoard服务器...");
    if(testClient.connect(TB_SERVER, TB_PORT)) {
        Serial.println("成功 - 网络通畅");
        testClient.stop();
    } else {
        Serial.println("失败 - 网络问题");
    }
    
    // MQTT状态详情
    Serial.print("MQTT连接状态: ");
    switch(client.state()) {
        case -4: Serial.println("MQTT_CONNECTION_TIMEOUT"); break;
        case -3: Serial.println("MQTT_CONNECTION_LOST"); break;
        case -2: Serial.println("MQTT_CONNECT_FAILED"); break;
        case -1: Serial.println("MQTT_DISCONNECTED"); break;
        case 0: Serial.println("MQTT_CONNECTED"); break;
        case 1: Serial.println("MQTT_CONNECT_BAD_PROTOCOL"); break;
        case 2: Serial.println("MQTT_CONNECT_BAD_CLIENT_ID"); break;
        case 3: Serial.println("MQTT_CONNECT_UNAVAILABLE"); break;
        case 4: Serial.println("MQTT_CONNECT_BAD_CREDENTIALS"); break;
        case 5: Serial.println("MQTT_CONNECT_UNAUTHORIZED"); break;
        default: Serial.println("未知状态"); break;
    }
    
    Serial.println("====================\n");
}




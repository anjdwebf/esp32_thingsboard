#include "mywifi.h"

const char* ssid = "Redmi Note 14 Pro+";
const char* password = "@4fanmeng";
// const char* ssid = "403";
// const char* password = "13828700965";

extern char* TB_SERVER;

void wifi_connect() 
{
  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED);
  Serial.println("WiFi Connected!");
  
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  
  // TB_SERVER = WiFi.localIP() 前三个，最后一个是.120
  String ipStr = WiFi.localIP().toString();
  int lastDotIndex = ipStr.lastIndexOf('.');   // 查找 IP 字符串中最后一个点 '.' 的位置
  if (lastDotIndex != -1) 
  {
    TB_SERVER = new char[ipStr.length() + 1];
    strncpy(TB_SERVER, ipStr.c_str(), lastDotIndex);
    TB_SERVER[lastDotIndex] = '\0';   // 添加字符串结束符
    strcat(TB_SERVER, ".120");   // 添加最后的.120
  } 
  else 
  {
    Serial.println("IP地址格式错误");
    return;
  }
  Serial.print("TB_SERVER: ");
  Serial.println(TB_SERVER);
}

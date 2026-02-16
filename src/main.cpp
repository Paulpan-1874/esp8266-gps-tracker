#include <Arduino.h>
#include <SoftwareSerial.h>
#include <sendATCommand.h>

SoftwareSerial gpsSerial;

// ******************** 全局变量 ********************
String imei = "";
String location = "";

// ******************** 功能函数 ********************
// 提取IMEI号
String extractIMEI() {
  String response = sendATCommand("ATI","获取IMEI");

  int imeiIndex = response.indexOf("IMEI: ");
  if (imeiIndex != -1) {
    String imeiLine = response.substring(imeiIndex);
    int endIndex = imeiLine.indexOf('\n');
    String imei;
    if (endIndex != -1) {
      imei = imeiLine.substring(6, endIndex);
    } else {
      imei = imeiLine.substring(6);
    }
    imei.trim();
    if (imei.length() > 0) {
      Serial.println("[成功✅]" + imei);
      Serial.println();
    } else {
      Serial.println("[失败❌] 未提取到IMEI号");
      Serial.println();
    }
  }
  return imei;
}

// 获取经纬度
String getLocation() {
  String response = sendATCommand("AT+GPSST","获取定位信息",5000);
  int locationIndex = response.indexOf("+GPSST: ");
  if (locationIndex != -1) {
    Serial.println("输出1");
    String locationLine = response.substring(locationIndex);
    int endIndex = locationLine.indexOf("\n");
    String location;
    if(endIndex != -1) {
      Serial.println("输出2");
      location = locationLine.substring(8, endIndex);
    } else {
      Serial.println("输出3");
      location = locationLine.substring(8);
    } 
    location.trim();
    Serial.println(location);
    if (location.length() > 0) {
      Serial.println("[提取成功✅]" + location);
      Serial.println();
    } else {
      Serial.println("[提取失败❌] 未提取到定位信息");
      Serial.println();
    }
  }
  return location;
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(115200, SWSERIAL_8N1, D2, D1, false, 256);
  
  // 等待串口就绪
  delay(10000);
  
  // 测试设备连接
  sendATCommand("AT","测试设备连接");
  // 获取设备信息
  sendATCommand("ATI","获取设备信息");
  // 获取IMEI号
  imei = extractIMEI();
  // 打开gps模块
  sendATCommand("AT+MGPSC=1","开启gps模块",5000);
  // 关闭NMEA输出
  sendATCommand("AT+MGPSGET=0","关闭NMEA输出");
  // 模块休眠
  // sendATCommand("AT+SYSSLEEP=1","模块自动休眠模式");
}

void loop() {
  // 获取定位信息
  location = getLocation();
  
  delay(30000);
}
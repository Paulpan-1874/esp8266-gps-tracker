#include <Arduino.h>
#include <SoftwareSerial.h>
#include <sendATCommand.h>

SoftwareSerial gpsSerial;

// 全局变量
bool isFirstBoot = true;

// ******************** 功能函数 ********************
// 提取IMEI号
void extractIMEI() {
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
}

void setup() {
  if (isFirstBoot) {
    Serial.println("[首次启动] 设备首次启动");
    isFirstBoot = false;
  }else{
    Serial.println("[唤醒] 设备唤醒");
  }

  // 等待串口就绪
  delay(3000);
  
  // 初始化硬件串口
  Serial.begin(115200);
  while (!Serial) {
    ; // 等待串口就绪
  }
  
  // 初始化软串口（GPS模块）- 设置更大的缓冲区
  gpsSerial.begin(115200, SWSERIAL_8N1, D2, D1, false, 256);
  while (!gpsSerial) {
    ; // 等待软串口就绪
  }

  // 测试设备连接
  sendATCommand("AT","测试设备连接");
  // 获取设备信息
  sendATCommand("ATI","获取设备信息");
  // 获取IMEI号
  extractIMEI();
  // 先关闭GPS模块
  sendATCommand("AT+MGPSC=0","关闭gps模块",10000);
  // 开启GPS模块
  sendATCommand("AT+MGPSC=1","开启gps模块",10000);
  // 关闭NMEA输出
  sendATCommand("AT+MGPSGET=0","关闭NMEA输出");
  
}

void loop() {
  // 获取定位信息
  sendATCommand("AT+GPSST","获取定位信息");
  delay(10000);
}
#include <Arduino.h>
#include <SoftwareSerial.h>
#include <sendATCommand.h>

SoftwareSerial gpsSerial;

void setup() {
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

  // 测试ATI指令
  sendATCommand("ATI","测试ATI指令");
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
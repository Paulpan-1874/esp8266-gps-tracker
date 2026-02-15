#include <Arduino.h>
#include <SoftwareSerial.h>
#include <sendATCommand.h>

// 软串口定义：D2接收，D1发送
SoftwareSerial gpsSerial(D2, D1); // RX, TX

void setup() {
  // 初始化硬件串口
  Serial.begin(115200);
  while (!Serial) {
    ; // 等待串口就绪
  }
  
  // 初始化软串口（GPS模块）
  gpsSerial.begin(115200);
  while (!gpsSerial) {
    ; // 等待软串口就绪
  }
  
  // 发送ATI指令
  sendATCommand("ATI","测试ATI指令");
}

void loop() {
  // 主循环
}
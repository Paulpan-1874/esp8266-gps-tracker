#include "WString.h"
#include <Arduino.h>
#include <SoftwareSerial.h>

// 软串口定义：D2接收，D1发送
SoftwareSerial gpsSerial(D2, D1); // RX, TX

// 发送AT指令并返回响应
String sendATCommand();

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
  
  Serial.println("开始测试AT指令...");
  
  // 发送ATI指令并获取响应
  String response = sendATCommand("ATI");
  Serial.println("GPS模块响应：" + response);
}

void loop() {
  // 主循环
}

String sendATCommand(String command, unsigned long timeout = 1000) {
  String response = "";
  
  // 清空接收缓冲区
  while (gpsSerial.available()) {
    gpsSerial.read();
  }
  
  // 发送指令
  gpsSerial.println(command);
  Serial.println("发送指令：" + command);
  
  // 等待响应
  unsigned long startTime = millis();
  while (millis() - startTime < timeout) {
    if (gpsSerial.available()) {
      response += gpsSerial.readStringUntil('\n');
    }
  }
  
  return response;
}
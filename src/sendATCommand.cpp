#include "sendATCommand.h"

// 清空串口接收缓冲区
void clearSerialBuffer() {
  while (gpsSerial.available()) {
    gpsSerial.read();
  }
}

// 发送AT指令
void sendCommand(String command, String description) {
  gpsSerial.println(command);
  Serial.println("[" + description + "]" + command);
  delay(1000);
}

// 接收并处理响应
String receiveResponse(unsigned long timeout, String description) {
  String response = "";
  unsigned long startTime = millis();
  
  while (millis() - startTime < timeout) {
    if (gpsSerial.available()) {
      String line = gpsSerial.readStringUntil('\n');
      Serial.println("[" + description + "]" + line);
      response += line;
      response += "\n";
    }
  }
  
  Serial.println(); // 输出空行，分隔不同的响应
  return response;
}

// 发送AT指令并返回响应（主函数）
String sendATCommand(String command, String description, unsigned long timeout) {
  clearSerialBuffer();
  sendCommand(command, description);
  return receiveResponse(timeout, description);
}
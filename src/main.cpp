/**
 * R200 RFID demonstration
 * Copyright (c) 2023 Alastair Aitchison, Playful Technology
 */ 

// INCLUDES

#include "R200.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

#define DEBUG

// GLOBALS
unsigned long lastResetTime = 0;
R200 rfid;

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); // Desativa brownout detector

  // Intitialise Serial connection (for debugging)
  Serial.begin(115200);
  Serial.println(__FILE__ __DATE__);
  SerialBT.begin("RFID-SIF-Detector");

  rfid.begin(&Serial2, 115200, 16, 17);

  // Get info
  rfid.dumpModuleInfo();
}

void loop() {
  rfid.loop();

  // Periodically re-send the read command
  //if(millis() - lastResetTime > 1000){
    //  digitalWrite(LED_BUILTIN, HIGH);
    rfid.poll();
    //rfid.dumpUIDToSerial();
    //rfid.getModuleInfo();
    //  digitalWrite(LED_BUILTIN, LOW);
    lastResetTime = millis();
  //}
 // delay(1000);
}
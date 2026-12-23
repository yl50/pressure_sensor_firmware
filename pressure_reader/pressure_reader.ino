#include <Arduino.h>
#include <SPI.h>
#include "FmaConversion.h"

const uint8_t CS[] = {10,9,8,7};
const uint16_t TARE_COUNT=100;
float tare[4]={0,0,0,0};
uint16_t accepted=0;
FmaSample readChannel(uint8_t pin) {
  SPI.beginTransaction(SPISettings(800000,MSBFIRST,SPI_MODE0));
  digitalWrite(pin,LOW);
  uint8_t hi=SPI.transfer(0);
  uint8_t lo=SPI.transfer(0);
  digitalWrite(pin,HIGH);
  SPI.endTransaction();
  return decodeFma(hi,lo);
}
void setup() {
  Serial.begin(115200);
  for (uint8_t pin: CS) { pinMode(pin,OUTPUT); digitalWrite(pin,HIGH); }
  SPI.begin();
}
void loop() {
  float f[4];
  for (int i=0;i<4;++i) {
    FmaSample s=readChannel(CS[i]);
    if(!s.valid()) { delay(100); return; }
    f[i]=countsToForce(s.counts);
  }
  if(accepted<TARE_COUNT) {
    for(int i=0;i<4;++i) tare[i]+=f[i];
    if(++accepted==TARE_COUNT) for(int i=0;i<4;++i) tare[i]/=TARE_COUNT;
  } else {
    for(int i=0;i<4;++i) {
      if(i) Serial.print(',');
      Serial.print(f[i]-tare[i],4);
    }
    Serial.println();
  }
  delay(100);
}

#pragma once
#include <driver/gpio.h>
bool pinOK(int p,bool adc=false){
 return p==0||p==1||p==3||(!adc&&(p==4||p==5||p==6||p==7||p==10));
}
bool validatePins(const Settings&s){
 uint32_t mask=0;
 for(int i=-3;i<9;i++){
  int p=i<0?s.pins[i+3]:s.io[i].pin;
  if(p==-1)continue;
  if(!pinOK(p,i>=3&&i<6)||(mask&(1U<<p)))return false;
  mask|=1U<<p;
  if(i>=0){
   if(!validText(s.io[i].name,32))return false;
   for(int j=0;j<i;j++)if(s.io[j].pin>=0&&!strcmp(s.io[j].name,s.io[i].name))return false;
  }
 }
 return true;
}
bool outputs[3],started[3],failed[3],savedOn[3],inputs[3],sample[3],ioDirty=true;
const char* sourceName[3]={"boot","boot","boot"};
uint32_t due[3],changed[3],edgeAt[3],lastStore;
uint32_t readingADC[3];
volatile uint32_t impulses[3],lastEdge[3],bounce[3];
portMUX_TYPE counterLock=portMUX_INITIALIZER_UNLOCKED;
void ARDUINO_ISR_ATTR countEdge(void* v){
 int i=(intptr_t)v;uint32_t now=micros();
 portENTER_CRITICAL_ISR(&counterLock);
 if(now-lastEdge[i]>=bounce[i]){impulses[i]++;lastEdge[i]=now;}
 portEXIT_CRITICAL_ISR(&counterLock);
}
String keyN(int i){return "v"+String(i);}
void storeIO(bool force=false){
 if(!force&&millis()-lastStore<60000)return;
 lastStore=millis();
 for(int i=0;i<3;i++){
  if(started[i]&&cfg.io[i].boot==2&&!cfg.io[i].pulse&&outputs[i]!=savedOn[i]){
   nv.putBool(keyN(i).c_str(),outputs[i]);savedOn[i]=outputs[i];
  }
  if(cfg.io[6+i].counter&&cfg.io[6+i].pin>=0){
   String k=keyN(i+3);uint32_t n=impulses[i];if(nv.getUInt(k.c_str(),0)!=n)nv.putUInt(k.c_str(),n);
  }
 }
}
bool relay(int i,bool on,const char* src){
 if(!*cfg.admin||!*cfg.ssid||i<0||i>2||cfg.io[i].pin<0||!started[i]||rebootAt)return false;
 auto &r=cfg.io[i];outputs[i]=on;sourceName[i]=src;
 digitalWrite(r.pin,on!=r.invert);due[i]=on&&r.pulse?(millis()+r.pulse)|1U:0;
 ioDirty=true;return true;
}
int activePins[3]={-1,-1,-1};bool inactiveLevel[3];
void silenceOutputs(){
 for(int i=0;i<3;i++)if(activePins[i]>=0)digitalWrite(activePins[i],inactiveLevel[i]);
}
void initIO(){
 analogReadResolution(12);
 for(int i=0;i<3;i++){
  auto &r=cfg.io[i];savedOn[i]=nv.getBool(keyN(i).c_str(),false);
  if(r.pin>=0){
   activePins[i]=r.pin;inactiveLevel[i]=r.invert;gpio_set_level((gpio_num_t)r.pin,r.invert);
   pinMode(r.pin,OUTPUT);digitalWrite(r.pin,r.invert);
  }
  if(cfg.pins[i]>=0)wires[i].begin(cfg.pins[i]);
  auto &in=cfg.io[i+6];if(in.pin<0)continue;
  pinMode(in.pin,INPUT_PULLUP);inputs[i]=sample[i]=digitalRead(in.pin);
  if(in.counter){
   impulses[i]=nv.getUInt(keyN(i+3).c_str(),0);bounce[i]=in.deb*1000U;
   attachInterruptArg(in.pin,countEdge,(void*)(intptr_t)i,in.fall?FALLING:RISING);
  }
 }
}
void tickIO(bool online){
 static uint32_t offlineAt=0,adcTime=0;
 if(online)offlineAt=0;else if(!offlineAt)offlineAt=millis();
 bool pollADC=millis()-adcTime>=500;if(pollADC)adcTime=millis();
 for(int i=0;i<3;i++){
  auto&r=cfg.io[i];
  if(r.pin>=0&&*cfg.admin&&*cfg.ssid){
   if(!started[i]&&uptimeMs>=uint32_t(r.delayS*1000)){
    started[i]=true;relay(i,!r.pulse&&(r.boot==1||(r.boot==2&&savedOn[i])),"boot");
   }
   if(online)failed[i]=false;
   if(started[i]&&!online&&cfg.broker[0]&&r.fail&&!failed[i]&&millis()-offlineAt>=uint32_t(r.wait*1000)){
    failed[i]=true;relay(i,r.fail==2,"mqtt-loss");
   }
   if(due[i]&&int32_t(millis()-due[i])>=0)relay(i,false,"timer");
  }
  if(pollADC&&cfg.io[i+3].pin>=0)readingADC[i]=analogRead(cfg.io[i+3].pin);
  auto &in=cfg.io[i+6];
  if(in.pin>=0&&!in.counter){
   bool x=digitalRead(in.pin);
   if(x!=sample[i]){sample[i]=x;changed[i]=millis();}
   if(inputs[i]!=x&&millis()-changed[i]>=uint32_t(in.deb)){inputs[i]=x;ioDirty=true;}
  }
 }
 storeIO();
}
uint32_t ioValue(int i){
 if(i<3)return outputs[i];
 if(i<6)return readingADC[i-3];
 return cfg.io[i].counter?impulses[i-6]:(inputs[i-6]!=cfg.io[i].invert);
}

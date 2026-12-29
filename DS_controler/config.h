#pragma once
#include "panel.h"

constexpr int LIMIT=50, LED_PIN=8, KEY_PIN=9, DATA_PIN=4;
constexpr bool LED_LOW=true;
constexpr char DEFAULT_HOST[]="ds-controler";
struct Slot { char rom[17], name[33]; int16_t offset; char note[81]; };
struct Spare {char id[17];int16_t offset;};
struct Channel{
 int pin=-1,boot=0,fail=0,wait=30,delayS=0,pulse=0,deb=40;
 bool invert=false,counter=false,fall=true;
 char name[33]={};
};
struct Curve{char id[17];float gain,bias;};
struct Settings {
  uint32_t magic;
  char ssid[33], key[65], host[33], broker[81], user[65], password[97];
  uint16_t port;
  Slot slots[LIMIT];
  uint32_t legacySum;
  Spare spare[LIMIT];
  uint8_t reserved; // Keep persistent structure layout stable
  int pins[3]={4,-1,-1},cap=25,period=5,pub=5;
  float dead=0;
  bool led=true,api=true,control=false,tls=false,ntp=true;
  char admin[65]={},bearer[65]={},device[49]="DS-controler",prefix[65]={},clockHost[81]="pool.ntp.org",ca[3073]={};
  char addr[16]={},mask[16]={},gateway[16]={},dns[16]={};
  Channel io[9];
  Curve curves[50]={};
  uint32_t generation=0,sum=0;
} cfg{}, draft{};
struct Reading { char id[17]; float temp;uint8_t error,bus;uint32_t good,bad,crc;uint64_t last;bool confirm85,duplicate; } probes[LIMIT];
WebServer web(80);
OneWire wires[3];
Preferences nv;
String identity,actualHost;
uint32_t rebootAt=0,held=0;
bool pendingIP=false;
uint32_t ipStart=0;
void rebootSoon(){rebootAt=millis()+650;}
void reply(int code,String msg){web.send(code,"text/plain; charset=utf-8",msg);}
String arg(String k){return web.arg(k);}
void jsonReply(JsonDocument &d){
 if(d.overflowed())return reply(503,"RAM");
 String s;if(!s.reserve(measureJson(d)+1))return reply(503,"RAM");
 serializeJson(d,s);web.sendHeader("Cache-Control","no-store");web.send(200,"application/json",s);
}
String base, token, wifiInfo;
int countFound=0, announce=0, flashes=0;
bool ap=false, trying=false, linked=false, mdns=false, overflow=false, fsOK=false;
uint32_t revision=0, lost=0, attempt=0, blinkStart=0, blinkPeriod=0, mqttRetry=0;
uint64_t uptimeMs=0;
int mqttCode=-1;

uint32_t checksum(const Settings &s){
  uint32_t c=2166136261UL;
  for(size_t i=0;i<offsetof(Settings,sum);i++) c=(c^((const uint8_t*)&s)[i])*16777619UL;
  return c;
}
// Only format a truly blank partition, never an existing unreadable filesystem.
bool mountSettingsFS(){
  if(LittleFS.begin(false))return true;
  const esp_partition_t *part=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,"spiffs");
  if(!part)return false;
  uint8_t bytes[512];
  for(size_t offset=0;offset<part->size;offset+=sizeof bytes){
    size_t n=part->size-offset; if(n>sizeof bytes)n=sizeof bytes;
    if(esp_partition_read(part,offset,bytes,n)!=ESP_OK)return false;
    for(size_t i=0;i<n;i++)if(bytes[i]!=0xff)return false;
    delay(1);
  }
  return LittleFS.begin(true);
}
const uint32_t MAGIC=0x44534331;
bool getCfg(const char* path,Settings& x){
 auto f=LittleFS.open(path,"r");
 return f && f.size()==sizeof x && f.read((uint8_t*)&x,sizeof x)==sizeof x && x.magic==MAGIC && x.sum==checksum(x);
}
const char* bank(uint32_t n){return (n&1)?"/cfg1":"/cfg0";}
bool commitSettings(){
 if(!fsOK)return false;
 if(cfg.magic==MAGIC&&!memcmp(&cfg,&draft,offsetof(Settings,generation)))return true;
 draft.magic=MAGIC;draft.generation=cfg.generation+1;draft.sum=checksum(draft);
 auto f=LittleFS.open(bank(draft.generation),"w");if(!f)return false;
 size_t n=f.write((uint8_t*)&draft,sizeof draft);f.close();
 if(n!=sizeof draft||!getCfg(bank(draft.generation),draft))return false;
 cfg=draft;revision++;announce=0;return true;
}
void defaults(Settings &x){
 x.~Settings();new(&x) Settings{};strcpy(x.host,DEFAULT_HOST);x.port=1883;
}
void loadSettings(){
 defaults(cfg);fsOK=mountSettingsFS();if(!fsOK)return;
 bool a=getCfg("/cfg0",cfg),b=getCfg("/cfg1",draft);
 if(b&&(!a||draft.generation>cfg.generation))cfg=draft;
 if(!a&&!b){
  defaults(cfg);
  if(LittleFS.exists("/cfg0")||LittleFS.exists("/cfg1")){fsOK=false;return;}
  if(LittleFS.exists("/config")){
   struct OldSlot{char rom[17],name[33];int16_t offset;};
   struct Old{uint32_t magic;char ssid[33],key[65],host[33],broker[81],user[65],password[97];uint16_t port;OldSlot slots[25];uint32_t legacy;Spare spare[25];uint8_t rf;uint32_t sum;};
   static Old o;auto f=LittleFS.open("/config","r");
   if(!f||f.read((uint8_t*)&o,sizeof o)!=sizeof o||o.magic!=0x44530201){fsOK=false;return;}
   uint32_t v=2166136261U;for(size_t i=0;i<offsetof(Old,sum);++i)v=(v^((uint8_t*)&o)[i])*16777619U;
   if(v!=o.sum){fsOK=false;return;}
   memcpy(&cfg,&o,offsetof(Old,slots));for(int i=0;i<25;i++){memcpy(&cfg.slots[i],&o.slots[i],sizeof(OldSlot));cfg.spare[i]=o.spare[i];}
   draft=cfg;if(commitSettings())LittleFS.remove("/config");
  }
 }
 if(nv.getBool("trial",false)){
  nv.putBool("trial",false);if(getCfg(bank(cfg.generation-1),draft)&&draft.generation+1==cfg.generation){
   uint32_t gen=cfg.generation;cfg=draft;cfg.generation=gen;cfg.magic=0;draft=cfg;commitSettings();
  }
 }
 revision=cfg.generation;
}
float corrected(const char*id,float raw){
 for(auto &k:cfg.curves)if(k.id[0]&&!strcmp(k.id,id))return raw*k.gain+k.bias;
 return raw;
}
int slotOf(const String &id){
  if(id.length())for(int i=0;i<LIMIT;i++)if(id==cfg.slots[i].rom)return i;
  return -1;
}
int indexOfProbe(const String &id){
  for(int i=0;i<countFound;i++)if(id==probes[i].id)return i;
  return -1;
}
float valueAt(int i){
  int j=indexOfProbe(cfg.slots[i].rom);
  return j<0?NAN:corrected(probes[j].id,probes[j].temp)+cfg.slots[i].offset/10.f;
}
#include "measure.h"
bool validText(String s,int maxLen,bool host=false){
  if(!s.length()||s.length()>(unsigned)maxLen)return false;
  for(char c:s)if(!(c>='a'&&c<='z') && !(c>='0'&&c<='9') && c!=(host?'-':'_'))return false;
  return !host||(!s.startsWith("-")&&!s.endsWith("-"));
}

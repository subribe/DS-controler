#pragma once
// A test keeps the original address list even if a probe disappears.
struct Stat {char id[17];uint8_t good,crc;float sum;};
Stat stats[LIMIT];
int statCount=0,rounds=0,foundTotal=0;
enum Task {IDLE, CAL, TEST};
Task running=IDLE,finished=IDLE,pending=IDLE;
uint32_t lastCycle=0,jobStart=0,jobNumber=0,cycleNo=0;
bool fresh=false,converted=false;
int correction(const char* id){
  int i=slotOf(id);if(i>=0)return cfg.slots[i].offset;
  for(auto &c:cfg.spare)if(!strcmp(id,c.id))return c.offset;
  return 0;
}
void remember(const char* id,int offset){
  Spare *empty=nullptr;
  for(auto &c:draft.spare){
    if(!strcmp(id,c.id)){empty=&c;break;}
    if(!c.id[0])empty=&c;
  }
  if(!empty){
    if(!offset)return;
    for(auto &c:draft.spare)if(indexOfProbe(c.id)<0){empty=&c;break;}
    if(!empty)empty=&draft.spare[0];
  }
  if(!offset){*empty={};return;}
  strcpy(empty->id,id);empty->offset=offset;
}
int busState[3]; bool readyBus[3];
void scanBus(){
  uint8_t a[8];char id[17];foundTotal=0;
  static Reading next[LIMIT];
  int used=0;bool seen[3]={};
  for(int bus=0;bus<3;bus++){
  if(cfg.pins[bus]<0)continue;
  auto &wire=wires[bus];wire.reset_search();int tries=0;
  while(++tries<=100 && wire.search(a)){
    yield();
    if(a[0]!=0x28 || OneWire::crc8(a,7)!=a[7])continue;
    for(int k=0;k<8;k++)sprintf(id+2*k,"%02X",a[k]);
    ++foundTotal;seen[bus]=true;
    int dup=-1;for(int z=0;z<used;z++)if(!strcmp(next[z].id,id))dup=z;
    if(dup>=0){next[dup].duplicate=true;continue;}
    int pos=used;
    if(used==cfg.cap){
      if(slotOf(id)<0)continue;
      for(pos=0;pos<cfg.cap;pos++)if(slotOf(next[pos].id)<0)break;
      if(pos==cfg.cap)continue;
    }else ++used;
    int j=indexOfProbe(id);
    next[pos]=j<0?Reading{}:probes[j];next[pos].bus=bus;next[pos].duplicate=false;
    strcpy(next[pos].id,id); next[pos].temp=j<0?NAN:probes[j].temp;
    next[pos].error=1;
  }
  }
  overflow=foundTotal>cfg.cap;
  for(int b=0;b<3;b++)busState[b]=cfg.pins[b]<0?0:!digitalRead(cfg.pins[b])?3:seen[b]?1:2;
  countFound=used;memcpy(probes,next,used*sizeof(Reading));
}
void readOnce(int j){
  uint8_t addr[8], data[9], any=0,all=255;
  auto &p=probes[j];p.temp=NAN;p.error=1;
  for(int k=0;k<8;k++){char pair[]={p.id[k*2],p.id[k*2+1],0};addr[k]=strtoul(pair,nullptr,16);}
  auto &wire=wires[p.bus];
  if(p.duplicate||!readyBus[p.bus]||!wire.reset())return;
  wire.select(addr);wire.write(0xBE);
  for(auto &b:data){b=wire.read();any|=b;all&=b;}
  if(!any||all==255)return;
  if(OneWire::crc8(data,8)!=data[8]){p.error=2;return;}
  float t=int16_t(data[0]|(data[1]<<8))/16.f;
  if((data[4]&0x60)!=0x60){
   if(wire.reset()){wire.select(addr);wire.write(0x4E);wire.write(data[2]);wire.write(data[3]);wire.write(0x7F);}
   return;
  }
  if(t>=-55 && t<=125){p.temp=t;p.error=0;}
}
void readProbe(int j){
 auto &p=probes[j];
 for(int n=0;n<3;n++){readOnce(j);if(!p.error)break;if(p.error==2)p.crc++;}
 if(p.temp==85&&!p.confirm85){p.confirm85=true;p.temp=NAN;p.error=1;}
 else p.confirm85=(p.temp==85);
 if(p.error)p.bad++;else{p.good++;p.last=uptimeMs;}
}
int statFor(const char* id){
  for(int k=0;k<statCount;k++)if(!strcmp(stats[k].id,id))return k;
  return -1;
}
void sensors(){
  static uint32_t start=0,scanAt=0,published=0;
  static bool first=true;
  static int next=-1;
  if(millis()-lastCycle>uint32_t(cfg.period*1000+30000)){ESP.restart();return;}
  if(next<0 && (first || pending || millis()-start>=(running?1000U:cfg.period*1000U))){
    if(!running && (first || millis()-scanAt>=10000 || pending)){
      scanBus();scanAt=millis();
    }
    first=false;
    if(pending){
      running=pending;pending=IDLE;jobStart=millis();rounds=0;
      statCount=countFound;memset(stats,0,sizeof stats);
      for(int i=0;i<countFound;i++)strcpy(stats[i].id,probes[i].id);
    }
    for(int b=0;b<3;b++)if(cfg.pins[b]>=0){auto &wire=wires[b];readyBus[b]=wire.reset();if(readyBus[b]){wire.skip();wire.write(0x44);}}
    start=millis();next=0;
  }
  if(next<0 || millis()-start<800)return;
  if(next<countFound){readProbe(next++);return;}
  next=-1;lastCycle=millis();cycleNo++;
  if(running){
    rounds++;
    for(int i=0;i<statCount;i++){
      if(!probes[i].error){stats[i].good++;stats[i].sum+=probes[i].temp;}
      else if(probes[i].error==2)stats[i].crc++;
    }
    if(running==TEST?rounds>=100:millis()-jobStart>=60000){
      finished=running;running=IDLE;scanAt=millis()-10000;
    }
  }
  fresh=true;
}

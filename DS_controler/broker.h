#pragma once
esp_mqtt_client_handle_t client=nullptr;
volatile bool connectedMQ=false,renew=false;
volatile int probeResult=0;
uint32_t connects=0,lastSent=0;
String willTopic;
struct Command{int n;bool on;};
QueueHandle_t cmds;
void onMQ(void*,esp_event_base_t,int32_t type,void* raw){
 auto ev=(esp_mqtt_event_handle_t)raw;
 if(type==MQTT_EVENT_CONNECTED){connectedMQ=true;renew=true;return;}
 if(type==MQTT_EVENT_DISCONNECTED){connectedMQ=false;return;}
 if(!cmds||type!=MQTT_EVENT_DATA||ev->retain||ev->current_data_offset||ev->data_len!=ev->total_data_len||ev->data_len>10||!ev->topic_len)return;
 String topic(ev->topic,(unsigned)ev->topic_len),v(ev->data,(unsigned)ev->data_len);
 if(topic=="homeassistant/status"){if(v=="online")renew=true;return;}
 for(int i=0;i<4;i++)if(topic==base+"/set/"+String(i)&&(v=="ON"||v=="OFF")){
  Command cmd{i,v=="ON"};xQueueSend(cmds,&cmd,0);
 }
}
void testEvent(void*,esp_event_base_t,int32_t t,void*){
 if(t==MQTT_EVENT_CONNECTED)probeResult=1;
 if(t==MQTT_EVENT_ERROR)probeResult=-1;
}
esp_mqtt_client_handle_t openMQ(Settings&s,bool test){
 esp_mqtt_client_config_t m={};
 String id=identity+(test?"_test":"");
 m.broker.address.hostname=s.broker;m.broker.address.port=s.port;
 m.broker.address.transport=s.tls?MQTT_TRANSPORT_OVER_SSL:MQTT_TRANSPORT_OVER_TCP;
 if(s.tls)m.broker.verification.certificate=s.ca;
 m.credentials.client_id=id.c_str();
 if(*s.user)m.credentials.username=s.user;
 if(*s.password)m.credentials.authentication.password=s.password;
 if(!test){m.session.last_will.topic=willTopic.c_str();m.session.last_will.msg="offline";m.session.last_will.retain=true;}
 m.network.timeout_ms=4000;m.network.reconnect_timeout_ms=15000;m.network.disable_auto_reconnect=test;
 m.buffer.size=4096;m.outbox.limit=16384;
 auto cl=esp_mqtt_client_init(&m);if(!cl)return nullptr;
 esp_mqtt_client_register_event(cl,MQTT_EVENT_ANY,test?testEvent:onMQ,nullptr);
 if(esp_mqtt_client_start(cl)!=ESP_OK){esp_mqtt_client_destroy(cl);return nullptr;}
 return cl;
}
bool publish(String topic,const String& payload,bool retain=true){
 return client&&connectedMQ&&esp_mqtt_client_enqueue(client,topic.c_str(),payload.c_str(),payload.length(),1,retain,true)>=0;
}
void disconnectBroker(){
 if(client){
  if(connectedMQ)esp_mqtt_client_publish(client,willTopic.c_str(),"offline",0,0,1);
  esp_mqtt_client_stop(client);esp_mqtt_client_destroy(client);client=nullptr;
 }
 connectedMQ=renew=false;if(cmds)xQueueReset(cmds);
}
int validCount(){int n=0;for(int j=0;j<countFound;j++)if(isfinite(probes[j].temp))n++;return n;}
const char* diagKeys[]={"ip","rssi","uptime","disconnects","active"};
const char* diagNames[]={"Adres IP","RSSI","Czas pracy","Rozłączenia Wi-Fi","Aktywne sondy"};
String field(int i){
 if(i<50)return String("sonda_")+(i<9?"0":"")+String(i+1);
 if(i<55)return diagKeys[i-50];
 if(i==67)return "restart";
 return String(i<58?"relay_":i<61?"adc_":i<64?"input_":"counter_")+String(1+(i-55)%3);
}
bool discovery(int i,bool erase=false){
 int k=i>=64?i-58:i-55;
 String key=field(i),uid=identity+"_"+key,domain=i==67?"button":i>=55&&i<58?"switch":i>=61&&i<64?"binary_sensor":"sensor";
 String topic="homeassistant/"+domain+"/"+uid+"/config";
 if(erase||(i>=55&&i<58&&!*cfg.admin)||(i<50&&!cfg.slots[i].rom[0])||(i>=55&&i<67&&(cfg.io[k].pin<0||(i>=61&&cfg.io[k].counter!=(i>=64)))))return publish(topic,"");
 DynamicJsonDocument d(2400);
 d["unique_id"]=uid;d["default_entity_id"]=domain+"."+uid;
 d["name"]=i<50?cfg.slots[i].name:i<55?diagNames[i-50]:i==67?"Restart ESP":cfg.io[k].name;
 d["device"]["identifiers"][0]=identity;d["device"]["name"]=cfg.device;
 d["device"]["configuration_url"]="http://"+WiFi.localIP().toString()+"/";
 d["availability"][0]["topic"]=willTopic;
 if(i==67||domain=="switch"){d["command_topic"]=base+"/set/"+String(i==67?3:k);d["retain"]=false;}
 if(i==67){d["payload_press"]="ON";d["entity_category"]="config";}
 else{
  d["state_topic"]=base+(i<55?"/state":"/io");d["value_template"]="{{ value_json."+key+" }}";
  if(domain=="sensor")d["expire_after"]=3*(cfg.period+cfg.pub)+35;
  if(i<50){
   d["availability_mode"]="all";d["availability"][1]["topic"]=base+"/state";
   d["availability"][1]["value_template"]="{{ 'online' if value_json."+key+" is number else 'offline' }}";
   d["device_class"]="temperature";d["unit_of_measurement"]="°C";d["state_class"]="measurement";
  }else if(i<55){d["entity_category"]="diagnostic";if(i==51){d["device_class"]="signal_strength";d["unit_of_measurement"]="dBm";}if(i==52){d["device_class"]="duration";d["unit_of_measurement"]="s";}}
 }
 String out;serializeJson(d,out);return !d.overflowed()&&publish(topic,out);
}
void brokerLoop(){
 if(!cmds||!linked||!cfg.broker[0]||rebootAt)return;
 if(!client){
  if(cfg.tls&&time(nullptr)<1700000000)return;
  if(millis()-mqttRetry<15000)return;
  mqttRetry=millis();base=*cfg.prefix?String(cfg.prefix):identity;willTopic=base+"/status";
  client=openMQ(cfg,false);return;
 }
 if(!connectedMQ)return;
 static bool force=true;static uint32_t ioTime=0,packetTime=0;
 if(renew){
  renew=false;connects++;announce=0;force=ioDirty=true;
  esp_mqtt_client_subscribe(client,"homeassistant/status",0);
  esp_mqtt_client_subscribe(client,(base+"/set/+").c_str(),0);
  publish(willTopic,"online");
 }
 Command cmd;
 while(cmds&&xQueueReceive(cmds,&cmd,0)){
  if(cmd.n==3){if(cmd.on)rebootSoon();}
  else relay(cmd.n,cmd.on,"MQTT");
 }
 if(announce<68&&millis()-packetTime>=40){
  packetTime=millis();if(discovery(announce))announce++;
  if(announce==68)force=ioDirty=true;
 }
 if(ioDirty||millis()-ioTime>=cfg.pub*1000U){
  StaticJsonDocument<768> io;
  for(int j=0;j<9;j++)if(cfg.io[j].pin>=0){
   String key=field(55+j+(j>=6&&cfg.io[j].counter?3:0));
   if(j<3||(j>=6&&!cfg.io[j].counter))io[key]=ioValue(j)?"ON":"OFF";else io[key]=ioValue(j);
  }
  String v;serializeJson(io,v);if(publish(base+"/io",v,false)){ioTime=millis();ioDirty=false;}
 }
 static float old[50];static uint32_t lastTry=0;
 if(!cycleNo||(!force&&(!fresh||millis()-lastTry<cfg.pub*1000U)))return;
 lastTry=millis();bool send=force||!cfg.dead||millis()-lastSent>=(cfg.pub*2+cfg.period)*1000U;
 DynamicJsonDocument d(5000);
 for(int i=0;i<50;i++)if(*cfg.slots[i].rom){
  float t=valueAt(i);if(isfinite(t)!=isfinite(old[i])||fabs(t-old[i])>=cfg.dead)send=true;
  if(isfinite(t))d[field(i)]=roundf(t*100)/100;else d[field(i)]=nullptr;
 }
 if(!send)return;
 d["ip"]=WiFi.localIP().toString();d["rssi"]=WiFi.RSSI();d["uptime"]=uptimeMs/1000;d["disconnects"]=lost;d["active"]=validCount();
 String out;serializeJson(d,out);
 if(!d.overflowed()&&publish(base+"/state",out,false)){
  for(int i=0;i<50;i++)old[i]=valueAt(i);
  lastSent=millis();force=fresh=false;
 }
}

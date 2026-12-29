#pragma once
template<size_t N> bool copyArg(String k,char (&dst)[N]){
 String v=arg(k);if(v.length()>=N)return false;
 memset(dst,0,N);v.toCharArray(dst,N);return true;
}
bool flag(String name){return arg(name)=="on"||arg(name)=="1";}
int integer(String k,int lo,int hi){
 String v=arg(k);long n=v.toInt();return v==String(n)&&n>=lo&&n<=hi?n:-999;
}
void bad(){reply(400,"Błędne dane / Invalid settings");}
void oldDiscovery(){
 if(!connectedMQ)return;
 for(int i=0;i<68;i++){
  String domain=i==67?"button":i>=55&&i<58?"switch":i>=61&&i<64?"binary_sensor":"sensor";
  String t="homeassistant/"+domain+"/"+identity+"_"+field(i)+"/config";
  esp_mqtt_client_publish(client,t.c_str(),"",0,0,1);
 }
}
void saveNetwork(){
 if(!copyArg("device",draft.device)||!*draft.device||!copyArg("prefix",draft.prefix))return bad();
 for(char c:arg("prefix"))if(!isalnum((unsigned char)c)&&c!='_'&&c!='-'&&c!='/')return bad();
 if(arg("prefix").endsWith("/")||arg("prefix").startsWith("/"))return bad();
 draft.tls=flag("tls")&&*draft.broker;
 if(arg("ca").length()&&!copyArg("ca",draft.ca))return bad();
 if(draft.tls&&(!cfg.ntp||time(nullptr)<1700000000||!strstr(draft.ca,"BEGIN CERTIFICATE")))return reply(422,"TLS: CA + NTP");
 if(strcmp(cfg.host,draft.host)&&mdns){
  IPAddress ip=MDNS.queryHost(draft.host,900);
  if(ip[0]&&ip!=WiFi.localIP())return reply(409,"mDNS: nazwa zajęta");
 }
 if(*draft.broker){
  probeResult=0;auto test=openMQ(draft,true);if(!test)return reply(503,"MQTT: RAM");
  uint32_t t=millis();while(!probeResult&&millis()-t<6500){tickIO(connectedMQ);delay(5);}
  bool ok=probeResult==1;esp_mqtt_client_stop(test);esp_mqtt_client_destroy(test);
  if(!ok)return reply(422,"MQTT: brak połączenia. Nie zapisano / Not saved.");
 }
 bool changed=strcmp(cfg.broker,draft.broker)||cfg.port!=draft.port;
 if(changed)oldDiscovery();
 disconnectBroker();
 if(!commitSettings())return reply(500,"Flash");
 if(mdns)MDNS.end();mdns=MDNS.begin(cfg.host);if(mdns)MDNS.addService("http","tcp",80);
 mqttRetry=millis()-15000;reply(200,*cfg.broker?"MQTT OK. Zapisano / Saved":"MQTT OFF");
}
void optionsPage(){
 DynamicJsonDocument d(9000);
 d["admin"]=bool(*cfg.admin);d["device"]=cfg.device;d["prefix"]=cfg.prefix;d["tls"]=cfg.tls;
 d["period"]=cfg.period;d["pub"]=cfg.pub;d["dead"]=cfg.dead;d["led"]=cfg.led;d["ntp"]=cfg.ntp;d["clockHost"]=cfg.clockHost;
 d["addr"]=cfg.addr;d["mask"]=cfg.mask;d["gateway"]=cfg.gateway;d["dns"]=cfg.dns;d["api"]=cfg.api;d["control"]=cfg.control;
 for(int j=0;j<3;j++)d["pins"][j]=cfg.pins[j];
 for(int j=0;j<9;j++){
  auto x=d["channels"][j].to<JsonObject>();auto&r=cfg.io[j];
  x["pin"]=r.pin;x["name"]=r.name;x["invert"]=r.invert;x["boot"]=r.boot;x["fail"]=r.fail;x["wait"]=r.wait;x["delayS"]=r.delayS;x["pulse"]=r.pulse;x["counter"]=r.counter;x["fall"]=r.fall;x["deb"]=r.deb;
 }
 jsonReply(d);
}
void extra(String a){
 bool restart=false;
 if(a=="sync"){announce=0;return reply(200,"MQTT Discovery");}
 if(a=="restart"){storeIO(true);rebootSoon();return reply(200,"Restart");}
 if(a=="relay"){
  if(!*cfg.admin||!relay(integer("i",0,2),flag("state"),"WebGUI"))return reply(409,"OFF / brak uprawnień");
  return reply(200,"OK");
 }
 if(a=="count"){
  int i=integer("i",0,2);int v=integer("value",0,2147483647);
  if(i<0||v<0||cfg.io[i+6].pin<0||!cfg.io[i+6].counter)return bad();
  portENTER_CRITICAL(&counterLock);impulses[i]=v;portEXIT_CRITICAL(&counterLock);storeIO(true);ioDirty=true;return reply(200,"OK");
 }
 if(a=="curve"){
  String id=arg("id");float x,y,u,v;
  if(indexOfProbe(id)<0||!numberValue(arg("x"),x)||!numberValue(arg("y"),y)||!numberValue(arg("u"),u)||!numberValue(arg("v"),v)||fabs(y-x)<5||fabs(x-u)>10||fabs(y-v)>10||(v-u)/(y-x)<=0)return bad();
  Curve* ptr=nullptr;for(auto&c:draft.curves){if(!c.id[0])ptr=&c;if(id==c.id){ptr=&c;break;}}
  if(!ptr)return reply(409,"50");
  id.toCharArray(ptr->id,17);ptr->gain=(v-u)/(y-x);ptr->bias=u-ptr->gain*x;
  int i=slotOf(id);if(i>=0)draft.slots[i].offset=0;else remember(id.c_str(),0);
 }else if(a=="general"){
  draft.cap=flag("large")?50:25;draft.led=flag("led");draft.ntp=flag("ntp");
  draft.period=integer("period",2,60);draft.pub=integer("pub",2,300);
  if(draft.period<2||draft.pub<2||!numberValue(arg("dead"),draft.dead)||draft.dead<0||draft.dead>10||!copyArg("clockHost",draft.clockHost)||(draft.ntp&&!*draft.clockHost)||(!draft.ntp&&cfg.tls))return bad();
  for(int j=0;j<3;j++)draft.pins[j]=integer("bus"+String(j),-1,10);
  restart=memcmp(cfg.pins,draft.pins,sizeof cfg.pins)||cfg.ntp!=draft.ntp||strcmp(cfg.clockHost,draft.clockHost);
 }else if(a=="channel"){
  int j=integer("i",0,8);if(j<0)return bad();auto&r=draft.io[j];
  r.pin=integer("pin",-1,10);r.invert=flag("invert");if(!copyArg("name",r.name))return bad();
  if(j<3){
   if(r.pin>=0&&!*cfg.admin)return reply(403,"Ustaw hasło administratora / Set admin password");
   r.boot=integer("boot",0,2);r.fail=integer("fail",0,2);r.wait=integer("wait",1,3600);r.delayS=integer("delayS",0,60);r.pulse=integer("pulse",0,60000);
   if(r.boot<0||r.fail<0||r.wait<1||r.delayS<0||r.pulse<0||(r.pulse&&(r.pulse<100||r.boot||r.fail==2)))return bad();
  }else if(j>=6){
   r.counter=flag("counter");r.fall=flag("fall");r.deb=integer("deb",0,1000);if(r.deb<0)return bad();
  }
  restart=memcmp(&r,&cfg.io[j],sizeof r);
 }else if(a=="access"){
  if(arg("admin").length()){
   if(arg("admin").length()<10||!copyArg("admin",draft.admin))return bad();
   draft.control=false;memset(draft.bearer,0,sizeof draft.bearer);restart=true;
  }
 }else if(a=="api"){
  draft.api=flag("api");draft.control=flag("control");
  if(draft.control){
   if(!*cfg.admin)return reply(403,"Administrator");
   if(arg("bearer").length()&&!copyArg("bearer",draft.bearer))return bad();
   if(strlen(draft.bearer)<24)return reply(400,"Token: min 24");
  }else memset(draft.bearer,0,sizeof draft.bearer);
 }else if(a=="ip"){
  IPAddress ip;
  if(!copyArg("addr",draft.addr)||!copyArg("gateway",draft.gateway)||!copyArg("mask",draft.mask)||!copyArg("dns",draft.dns))return bad();
  if(*draft.addr&&(!ip.fromString(draft.addr)||!ip.fromString(draft.gateway)||!ip.fromString(draft.mask)||!ip.fromString(draft.dns)))return bad();
  if(!memcmp(cfg.addr,draft.addr,64))return reply(200,"OK");
  if(!nv.putBool("trial",true))return reply(500,"NVS");
  if(!commitSettings()){nv.putBool("trial",false);return reply(500,"Flash");}
  pendingIP=true;ipStart=millis();reply(200,"90 s: potwierdź IP / confirm IP");delay(200);
  WiFi.disconnect();WiFi.mode(WIFI_OFF);linked=false;disconnectBroker();if(mdns)MDNS.end();mdns=false;
  WiFi.mode(WIFI_STA);if(!*cfg.addr)WiFi.config(INADDR_NONE,INADDR_NONE,INADDR_NONE);connectWiFi(false);return;
 }else if(a=="reset"){
  String section=arg("section");
  if(section=="all"){oldDiscovery();disconnectBroker();defaults(draft);restart=true;}
  else if(section=="io"){for(auto&r:draft.io)r=Channel{};restart=true;}
  else if(section=="sensors"){for(auto&r:draft.slots)r={};for(auto&r:draft.spare)r={};for(auto&r:draft.curves)r={};}
  else if(section=="api"){draft.api=true;draft.control=false;memset(draft.bearer,0,sizeof draft.bearer);}
  else if(section=="mqtt"){oldDiscovery();disconnectBroker();draft.broker[0]=draft.user[0]=draft.password[0]=draft.prefix[0]=draft.ca[0]=0;draft.port=1883;draft.tls=false;}
  else if(section=="general"){draft.period=draft.pub=5;draft.dead=0;draft.led=draft.ntp=true;draft.cap=25;strcpy(draft.clockHost,"pool.ntp.org");draft.pins[0]=4;draft.pins[1]=draft.pins[2]=-1;restart=true;}
  else return bad();
 }else return bad();
 for(int i=draft.cap;i<50;i++)if(*draft.slots[i].rom)return reply(409,"Zwolnij numery / Free slots 26–50");
 if(!validatePins(draft))return reply(409,"Konflikt GPIO lub nazwy / GPIO or name conflict");
 if(restart)storeIO(true);
 if(!commitSettings())return reply(500,"Flash");
 if(restart){
  silenceOutputs();
  if(a=="channel"){int k=arg("i").toInt();if(k<3)nv.remove(keyN(k).c_str());}
  if(a=="reset"&&(arg("section")=="all"||arg("section")=="io")){nv.clear();if(arg("section")=="all"){LittleFS.remove(bank(cfg.generation-1));LittleFS.remove("/config");}}
  rebootSoon();
 }
 reply(200,restart?"Restart":"OK");
}

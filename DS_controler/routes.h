#pragma once
bool accessPanel(){
 if(ap||!*cfg.admin||web.authenticate("admin",cfg.admin))return true;
 web.requestAuthentication();return false;
}
void apiPage(bool diagnostics){
 if(ap||!cfg.api)return reply(404,"OFF");
 DynamicJsonDocument d(18000);
 if(!diagnostics){
  auto list=d.createNestedArray("sensors");
  for(int i=0;i<50;i++)if(cfg.slots[i].rom[0]){
   auto o=list.createNestedObject();o["number"]=i+1;o["id"]=cfg.slots[i].rom;o["name"]=cfg.slots[i].name;
   float t=valueAt(i);o["available"]=isfinite(t);if(isfinite(t))o["temperature"]=roundf(t*100)/100;else o["temperature"]=nullptr;
  }
 }else{
  d["uptime"]=uptimeMs/1000;d["rssi"]=WiFi.RSSI();d["mqtt"]=connectedMQ;d["disconnects"]=lost;d["freeHeap"]=ESP.getFreeHeap();d["cycle"]=cycleNo;
  for(int i=0;i<3;i++)d["bus"][i]=busState[i];
 }
 auto a=d.createNestedArray("io");
 for(int i=0;i<9;i++)if(cfg.io[i].pin>=0){auto o=a.createNestedObject();o["name"]=cfg.io[i].name;o["type"]=field(55+i+(i>=6&&cfg.io[i].counter?3:0));o["value"]=ioValue(i);}
 jsonReply(d);
}
void routes(){
 const char* headers[]={"Authorization"};web.collectHeaders(headers,1);
 web.on("/",HTTP_GET,[]{if(accessPanel()){web.sendHeader("Cache-Control","no-store");web.send_P(200,"text/html; charset=utf-8",PANEL);}});
 web.on("/data",HTTP_GET,[]{if(accessPanel())statusPage();});
 web.on("/options",HTTP_GET,[]{if(!ap&&accessPanel())optionsPage();else if(ap)reply(403,"AP");});
 web.on("/job",HTTP_GET,[]{if(!ap&&accessPanel())jobPage();else if(ap)reply(403,"AP");});
 web.on("/scan",HTTP_GET,[]{
  if(!ap)return reply(403,"AP only");
  int n=WiFi.scanComplete();if(n<0){if(n==WIFI_SCAN_FAILED)WiFi.scanNetworks(true);return reply(202,"[]");}
  DynamicJsonDocument d(4096);auto a=d.to<JsonArray>();for(int i=0;i<n&&i<35;i++)a.add(WiFi.SSID(i));WiFi.scanDelete();jsonReply(d);
 });
 web.on("/save",HTTP_POST,[]{
  if(!accessPanel())return;
  if(pendingIP){
   if(arg("action")!="confirm"||arg("token")!=token)return reply(409,"Confirm IP");
   nv.putBool("trial",false);pendingIP=false;return reply(200,"OK");
  }
  saveRequest();
 });
 web.on("/api/temperatures",HTTP_GET,[]{apiPage(false);});
 web.on("/api/diagnostics",HTTP_GET,[]{apiPage(true);});
 web.on("/api/relay",HTTP_POST,[]{
  if(ap||!*cfg.admin||!cfg.control||web.header("Authorization")!=String("Bearer ")+cfg.bearer)return reply(403,"OFF");
  int n=integer("number",1,3),v=integer("state",0,1);
  if(n<1||v<0||!relay(n-1,v,"API"))return reply(409,"Unavailable");
  web.send(200,"application/json",String("{\"state\":")+String(v)+"}");
 });
}

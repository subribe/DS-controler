void blink(int n,int interval){flashes=n*2;blinkPeriod=interval;blinkStart=millis();}
void updateLED(){
  bool on=ap || (linked && millis()%5000<70);
  if(trying || (!ap&&!linked))on=(millis()/120)%2==0;
  if(flashes){
    uint32_t step=(millis()-blinkStart)/blinkPeriod;
    if(step>=(uint32_t)flashes)flashes=0;
    else on=!(step%2);
  }
  if(!cfg.led)on=false;
  if(held>=10000)on=millis()/(140)%2;
  digitalWrite(LED_PIN,on!=LED_LOW);
}
void hotspot(){
  disconnectBroker();
  if(mdns){MDNS.end();mdns=false;}
  WiFi.disconnect();WiFi.mode(WIFI_OFF);WiFi.setHostname(cfg.host);
  WiFi.mode(WIFI_AP_STA);WiFi.softAP("DS-controler");
  ap=true;linked=trying=false;
}
String candidateSSID,candidateKey;
void connectWiFi(bool trial){
  trying=trial;attempt=millis();
  WiFi.mode(trial?WIFI_AP_STA:WIFI_STA);
  if(!trial&&*cfg.addr){
   IPAddress a,g,m,n;a.fromString(cfg.addr);g.fromString(cfg.gateway);m.fromString(cfg.mask);n.fromString(cfg.dns);WiFi.config(a,g,m,n);
  }
  WiFi.begin(trial?candidateSSID.c_str():cfg.ssid,trial?candidateKey.c_str():cfg.key);
}
void network(){
  if(ap&&!trying)return;
  if(WiFi.status()==WL_CONNECTED && WiFi.localIP()[0]){
    if(trying){
      draft=cfg; candidateSSID.toCharArray(draft.ssid,sizeof draft.ssid);
      candidateKey.toCharArray(draft.key,sizeof draft.key);
      if(!commitSettings()){wifiInfo="Błąd zapisu";hotspot();return;}
      WiFi.softAPdisconnect(true); WiFi.mode(WIFI_STA);ap=trying=false;
      candidateKey="";wifiInfo="";
    }
    if(!linked){
      linked=true;blink(3,500);actualHost=cfg.host;mdns=MDNS.begin(cfg.host);
      if(cfg.ntp)configTime(0,0,cfg.clockHost);
      if(mdns)MDNS.addService("http","tcp",80);
      mqttRetry=millis()-15000UL;
    }
  } else {
    if(linked){linked=false;lost++;disconnectBroker();if(mdns)MDNS.end();mdns=false;attempt=millis();}
    if(millis()-attempt>=20000){
      if(trying){wifiInfo="Nie udało się połączyć. Sprawdź SSID i hasło.";candidateKey="";hotspot();blink(15,100);}
      else connectWiFi(false);
    }
  }
}
void button(){
 static bool down=false;static uint32_t since;
 if(!digitalRead(KEY_PIN)){if(!down){down=true;since=millis();}held=millis()-since;return;}
 if(!down)return;
 down=false;uint32_t t=held;held=0;
 if(t<10000)return;
 if(pendingIP){nv.putBool("trial",false);pendingIP=false;}
 draft=cfg;memset(draft.ssid,0,sizeof draft.ssid);memset(draft.key,0,sizeof draft.key);
 strcpy(draft.host,DEFAULT_HOST);draft.addr[0]=0;
 {memset(draft.admin,0,sizeof draft.admin);memset(draft.bearer,0,sizeof draft.bearer);draft.control=false;}
 if(commitSettings()){nv.putBool("trial",false);pendingIP=false;rebootSoon();}
}

bool watchdogReady=false;
void statusPage(){
  DynamicJsonDocument d(6000);
  d["total"]=foundTotal;d["cycle"]=cycleNo;
  d["job"]=int(running?running:pending);
  d["ap"]=ap;d["trial"]=trying;d["msg"]=fsOK?wifiInfo:String("Błąd pamięci ustawień");
  d["token"]=token;d["rev"]=revision;d["host"]=cfg.host;d["ssid"]=cfg.ssid;
  d["ip"]=ap?WiFi.softAPIP().toString():WiFi.localIP().toString();
  d["rssi"]=WiFi.RSSI();d["up"]=(uint32_t)(uptimeMs/1000);d["lost"]=lost;
  d["mqtt"]=connectedMQ;d["err"]=cfg.tls&&time(nullptr)<1700000000?-12:-1;d["over"]=overflow;
  if(ap){d["rows"].to<JsonArray>();return jsonReply(d);}
  d["limit"]=cfg.cap;d["heap"]=ESP.getFreeHeap();d["flash"]=ESP.getSketchSize();d["reset"]=int(esp_reset_reason());d["wdt"]=watchdogReady;d["mac"]=WiFi.macAddress();
  d["connections"]=connects;d["trialIP"]=pendingIP;d["time"]=time(nullptr);
  for(int j=0;j<3;j++){d["buses"][j]=busState[j];d["source"][j]=sourceName[j];}
  for(int j=0;j<9;j++)if(cfg.io[j].pin>=0)d["io"][String(j)]=ioValue(j);
  if(!ap){d["broker"]=cfg.broker;d["user"]=cfg.user;d["port"]=cfg.port;d["secret"]=bool(cfg.password[0]);}
  String out;
  if(d.overflowed() || !out.reserve(1800+300*(countFound+cfg.cap)))return reply(503,"Brak RAM");
  size_t headerLength=serializeJson(d,out);
  if(headerLength<2 || headerLength!=out.length())return reply(503,"Brak RAM");
  out.remove(headerLength-1);
  out+=F(",\"rows\":[");bool first=true;
  for(int i=0;i<LIMIT+countFound;i++){
    bool assigned=i<LIMIT;
    const char* id=assigned?cfg.slots[i].rom:probes[i-LIMIT].id;
    if(!id[0]||(!assigned && slotOf(id)>=0))continue;
    if(!first)out+=',';
    first=false;
    StaticJsonDocument<768> row;
    row["id"]=id;row["n"]=assigned?i+1:0;row["name"]=assigned?cfg.slots[i].name:"";
    int idx=indexOfProbe(id);
    if(assigned)row["note"]=cfg.slots[i].note;
    if(idx>=0){
     auto&p=probes[idx];row["bus"]=p.bus+1;row["raw"]=p.temp;row["ok"]=p.good;row["errors"]=p.bad;row["crc"]=p.crc;row["dup"]=p.duplicate;
     if(p.last)row["age"]=(uptimeMs-p.last)/1000;
    }
    for(auto &k:cfg.curves)if(!strcmp(k.id,id)){row["gain"]=k.gain;row["bias"]=k.bias;}
    row["offset"]=correction(id)/10.f;
    float t=assigned?valueAt(i):corrected(id,probes[i-LIMIT].temp)+correction(id)/10.f;
    if(isfinite(t))row["t"]=roundf(t*100)/100;else row["t"]=nullptr;
    // Keep the existing envelope even when the JSON writer replaces a String.
    char item[900];
    size_t written=serializeJson(row,item,sizeof item);
    if(row.overflowed() || written>=sizeof item)return reply(500,"JSON sondy");
    out+=item;
  }
  out+="]}";web.sendHeader("Cache-Control","no-store");web.send(200,"application/json",out);
}
void saveRequest(){
  if(web.arg("token")!=token || web.arg("rev")!=String(revision))return reply(409,"Odśwież stronę. Konfiguracja się zmieniła.");
  String action=web.arg("action");draft=cfg;
  if(action=="wifi" && ap && !trying){
    candidateSSID=web.arg("ssid");candidateKey=web.arg("pass");
    if(!candidateSSID.length()||candidateSSID.length()>32||candidateKey.length()>63)return reply(400,"Sprawdź dane Wi-Fi");
    reply(200,"Łączenie… Po sukcesie otwórz ds-controler.local w sieci domowej.");
    wifiInfo="Łączenie…";connectWiFi(true);return;
  }
  if(ap)return reply(403,"Wi-Fi only");
  if(action=="relay")return extra(action);
  if(action=="stop"){pending=running=finished=IDLE;rounds=statCount=0;jobNumber++;return reply(200,"Przerwano.");}
  if(running||pending)return reply(409,"Poczekaj na zakończenie pomiarów.");
  if(action=="test" || action=="cal"){
    if(!countFound)return reply(409,"Brak podłączonych sond.");
    pending=action=="test"?TEST:CAL;finished=IDLE;rounds=statCount=0;jobNumber++;
    return reply(200,"Rozpoczęto pomiary.");
  }
  if(action=="swap")return swapProbes();
  if(action=="apply"||action=="zero")return calibrate(action=="zero");
  if(action=="slot"){
    String id=web.arg("id"),name=web.arg("name"),num=web.arg("n");
    int old=slotOf(id),n=num.toInt();
    if(id.length()!=16 || (old<0 && indexOfProbe(id)<0) || num!=String(n)||n<0||n>cfg.cap)return reply(400,"Błędna sonda lub numer");
    if(n && draft.slots[n-1].rom[0] && old!=n-1)return reply(409,"Numer zajęty");
    if(old>=0){
      if(!n)remember(id.c_str(),draft.slots[old].offset);
      draft.slots[old]={};
    }
    if(n){
      name.toLowerCase();
      for(int k=0;k<LIMIT;k++)if(draft.slots[k].rom[0]&&name==draft.slots[k].name)
        return reply(409,"Nazwa zajęta przez sondę nr "+String(k+1)+".");
      remember(id.c_str(),0);
      float off;if(!numberValue(web.arg("offset"),off))return reply(400,"Błędna korekta.");
      if(!validText(name,32)|| !isfinite(off)||fabs(off)>10)return reply(400,"Sprawdź nazwę i korektę");
      Slot &s=draft.slots[n-1];id.toCharArray(s.rom,17);name.toCharArray(s.name,33);s.offset=lroundf(off*10);
      if(arg("note").length()>80)return reply(400,"Notatka: max 80 B");
      arg("note").toCharArray(s.note,sizeof s.note);
    }else if(old<0)return reply(200,"Sonda już jest nieprzypisana");
  }else if(action=="network"&&!ap){
    String h=web.arg("host"),b=web.arg("broker"),u=web.arg("user"),p=web.arg("pass");
    b.trim();
    bool disable=web.arg("disable")=="on";
    if(disable){b="";p="";}
    if(!disable && !b.length())return reply(400,"Podaj adres brokera lub zaznacz Wyłącz MQTT.");
    if(!disable && (b.indexOf('/')>=0 || b.indexOf(':')>=0 || b.indexOf(' ')>=0))return reply(400,"Wpisz sam adres brokera, bez protokołu i portu.");
    long port=web.arg("port").toInt();
    if(!validText(h,32,true)||b.length()>80||u.length()>64||p.length()>96||port<1||port>65535)return reply(400,"Sprawdź ustawienia");
    h.toCharArray(draft.host,33);b.toCharArray(draft.broker,81);u.toCharArray(draft.user,65);draft.port=port;
    if(disable||p.length()||web.arg("clear")=="on"||b!=cfg.broker||port!=cfg.port)p.toCharArray(draft.password,97);
    if(!disable && draft.password[0] && !draft.user[0])return reply(400,"Podaj login do hasła MQTT. Nie zapisano zmian.");
    return saveNetwork();
  }else return extra(action);
  if(!commitSettings())return reply(500,"Błąd zapisu");
  reply(200,web.arg("n")=="0"?"Usunięto przypisanie sondy.":"Zapisano poprawnie.");
}

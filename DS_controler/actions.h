#pragma once
void jobPage(){
  String out;
  if(!out.reserve(4500))return reply(503,"Brak RAM");
  out=F("{\"id\":");out+=jobNumber;
  out+=F(",\"mode\":");out+=int(running?running:(pending?pending:finished));
  out+=F(",\"done\":");out+=int(finished!=IDLE);
  out+=F(",\"rounds\":");out+=rounds;
  out+=F(",\"elapsed\":");out+=running?(millis()-jobStart)/1000:0;
  out+=F(",\"rows\":[");
  for(int i=0;i<statCount;i++){
    auto &s=stats[i];if(i)out+=',';
    out+="[\"";out+=s.id;out+="\",";out+=int(s.good);out+=',';out+=int(s.crc);out+=',';
    out+=s.good?String(s.sum/s.good,5):String("null");out+="]";
  }
  out+="]}";web.sendHeader("Cache-Control","no-store");web.send(200,"application/json",out);
}
void swapProbes(){
  String a=web.arg("a"),b=web.arg("b");
  int i=slotOf(a),j=slotOf(b);
  if(a==b || (i<0 && j<0) || (i<0 && indexOfProbe(a)<0) || (j<0 && indexOfProbe(b)<0))
    return reply(409,"Wybierz dwie sondy, w tym przynajmniej jedną przypisaną.");
  int ca=correction(a.c_str()),cb=correction(b.c_str());
  if(i>=0){b.toCharArray(draft.slots[i].rom,17);draft.slots[i].offset=cb;}
  else {remember(a.c_str(),0);remember(b.c_str(),cb);}
  if(j>=0){a.toCharArray(draft.slots[j].rom,17);draft.slots[j].offset=ca;}
  else {remember(b.c_str(),0);remember(a.c_str(),ca);}
  if(!commitSettings())return reply(500,"Błąd zapisu.");
  reply(200,"Zamieniono sondy.");
}
bool numberValue(const String &s,float &x){
  char *end;x=strtof(s.c_str(),&end);
  return s.length() && !*end && isfinite(x);
}
void calibrate(bool zero){
  float target=0;
  String ref=web.arg("ref");
  if(!zero){
    if(finished!=CAL || web.arg("job")!=String(jobNumber))return reply(409,"Powtórz kalibrację.");
    if(ref.length()){
      int k=statFor(ref.c_str());
      if(k<0||!rounds||stats[k].good!=rounds)return reply(409,"Brak pełnego pomiaru wzorca.");
      target=corrected(ref.c_str(),stats[k].sum/rounds)+correction(ref.c_str())/10.f;
    }else if(!numberValue(web.arg("target"),target)||target< -55||target>125)return reply(400,"Błędna temperatura.");
  }
  String ids=web.arg("ids");
  if(!ids.length()||ids.length()%16 || ids.length()>16*LIMIT)return reply(400,"Zaznacz sondy.");
  for(unsigned pos=0;pos<ids.length();pos+=16){
    String id=ids.substring(pos,pos+16);
    int s=slotOf(id),k=statFor(id.c_str()),j=indexOfProbe(id);
    if(j<0 && (s<0||!zero))return reply(409,"Sonda niedostępna.");
    int off=0;
    if(!zero){
      if(k<0 || !rounds || stats[k].good!=rounds || !isfinite(probes[j].temp))
        return reply(409,"Niepełna seria pomiarów. Odznacz sondę lub powtórz.");
      off=lroundf(10*(target-corrected(id.c_str(),stats[k].sum/rounds)));
      if(abs(off)>100)return reply(400,"Korekta przekracza ±10 °C.");
    }
    if(zero)for(auto &curve:draft.curves)if(id==curve.id)curve={};
    if(s>=0)draft.slots[s].offset=off;else remember(id.c_str(),off);
  }
  if(!commitSettings())return reply(500,"Błąd zapisu.");
  finished=IDLE;statCount=0;rounds=0;
  reply(200,zero?"Wyzerowano korekty.":"Zapisano korekty.");
}

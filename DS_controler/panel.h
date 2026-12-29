const char PANEL[] PROGMEM=R"DSHTML(
<!doctype html><html lang="pl"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>DS-controler</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#eee;color:#222;font:15px Arial,sans-serif}
main,header>div{max-width:980px;margin:auto;padding:0 16px}
header{background:#292929;color:white}header>div{display:flex;align-items:center;justify-content:space-between;height:58px}
strong{font-size:21px;letter-spacing:-.7px}small,#info,output{font-size:13px;color:#555}header small{color:#ddd}
nav{display:flex;border-bottom:1px solid #bbb;margin-bottom:16px}
input,select,button{font:inherit;color:inherit;background:white;border:1px solid #bbb;padding:8px;border-radius:4px;min-height:40px;min-width:0;width:100%}
button{cursor:pointer;width:auto;background:#363636;color:white;padding:9px 18px;border:0}
nav button{background:none;color:#555;padding:16px 21px 13px;border-radius:0;border-bottom:3px solid transparent}
nav .sel{font-weight:bold;border-color:#333;color:#111}
#info{margin-bottom:12px}#msg{display:block;position:sticky;top:0;background:#ddd;z-index:2;font-weight:bold}
#msg:not(:empty){padding:12px;margin:10px 0}
#rows,form,.block{background:white;border:1px solid #ccc}
.r{display:grid;grid-template-columns:78px 162px 103px minmax(120px,1fr) 85px 96px;align-items:center;gap:12px;padding:12px;border-bottom:1px solid #ddd}
.r:last-child{border:0}.head{background:#ddd;font-size:13px;color:#444}
code{font:14px monospace}b{font:600 19px Arial;font-variant-numeric:tabular-nums}
.act{display:flex;gap:6px;justify-content:end}.act button{background:#f7f7f7;border:1px solid #ccc;width:44px;padding:6px;display:grid;place-items:center}
.act button:hover{background:#e8e8e8}svg{width:24px;height:24px}button:disabled{opacity:.35;cursor:default}
input:invalid{border:2px dashed #555}label{display:block;font-size:13px;color:#555}
form,.block{max-width:570px;padding:18px;margin:14px auto;line-height:1.55}
form input{margin:4px 0 12px;font-size:16px}
input[type=checkbox]{width:17px;min-height:16px;vertical-align:middle}
h3{margin:0 0 12px}footer{margin:20px auto;color:#666;font:12px monospace}
[hidden]{display:none!important}
@media(max-width:810px){
.r{grid-template-columns:73px 1fr 96px;gap:9px;padding:14px 10px}.head{display:none}
.r code{grid-row:2;grid-column:1/3}.r b{grid-column:2;grid-row:1;text-align:right}
.r .act{grid-row:1;grid-column:3}.r .name{grid-row:3;grid-column:1/3}
.r .off{grid-row:3;grid-column:3}.r:after{content:"Korekta °C";font-size:12px;grid-column:3;grid-row:2;color:#555}
main,header>div{padding:0 9px}input,select{font-size:16px}header small{font-size:12px}
}
header strong{display:flex;align-items:center;gap:8px;white-space:nowrap}header strong svg{width:32px;height:38px}header small{text-align:right;margin-left:10px;line-height:1.35}
@media(max-width:390px){header strong{font-size:18px;gap:5px}header strong svg{width:28px}}
#msg{position:fixed;inset:auto 12px 12px auto;max-width:min(420px,90vw);border-radius:5px;background:#215b38;color:white;font-weight:400;box-shadow:0 3px 14px #0002}
#msg.error{background:#953630}.fresh{background:#fff0f0}.found{background:#dcf4df}
#warning,.warn{color:#a22;font-size:14px}.warn:not(:empty){grid-column:1/-1}
#warning:not(:empty){padding:12px;background:#ffe4e4;margin-bottom:12px}
.tools{display:flex;gap:8px;flex-wrap:wrap;margin:12px 0;align-items:center}
.tools button{font-size:14px;padding:8px 12px}button:hover:not(:disabled){filter:brightness(1.2)}
.pick{display:flex;gap:6px;align-items:center}.pick input{flex-shrink:0}
.r{grid-template-columns:104px 155px 102px minmax(110px,1fr) 80px 96px}
#lab .block{max-width:none}#lab label{font-size:14px}
#lab input[type=number],#lab select{max-width:250px;display:block;margin:4px 0}
progress{width:100%;accent-color:#444}table{width:100%;border-collapse:collapse;font-size:14px}
td,th{text-align:right;padding:8px 4px;border-bottom:1px solid #ddd}td:first-child,th:first-child{text-align:left;overflow-wrap:anywhere;max-width:210px}
footer{line-height:1.9;display:flex;flex-wrap:wrap;justify-content:space-between}
input[type=checkbox]{accent-color:#444}#result{margin-top:8px}
@media(max-width:820px){
nav button{font-size:14px;padding:14px 6px;flex:auto}.head{display:none}.r{grid-template-columns:91px 1fr 91px;gap:6px;padding:12px 7px}.r b{font-size:16px;white-space:nowrap}.act{gap:4px}.act button{width:41px}.r:after{grid-column:3;grid-row:2;content:"Korekta °C";font-size:12px}.r code{grid-area:2/1/3/3}.r .name{grid-area:3/1/4/3}.r .off{grid-area:3/3}.r .act{grid-area:1/3}
#lab .block{padding:10px}table{font-size:12px;table-layout:fixed}td,th{padding:8px 2px;overflow-wrap:anywhere}td:first-child,th:first-child{width:33%}
}
nav{flex-wrap:wrap}nav button{padding:14px 11px}form small,.block small{display:block;margin-bottom:10px}textarea,pre{width:100%;overflow:auto}summary{cursor:pointer;padding:7px 0;font-weight:bold}details{margin:8px 0}.memo{grid-column:1/-1;font-size:13px;min-height:32px}.memo:placeholder-shown:not(:focus){background:transparent;border:0;border-bottom:1px dotted #bbb}.r{row-gap:4px}#filter{margin-bottom:14px}#report{max-width:none}#io form{margin:8px auto}form select{margin:5px 0}#confirmIP{background:#a63421}#mapping{overflow-wrap:anywhere}#msg{white-space:pre-line}
html.dark{color-scheme:dark}html.dark body{background:#181818;color:#eee}.dark :is(#rows,form,.block,.head,input,select,textarea,#filter){background:#292929;color:#eee;border-color:#555}.dark :is(nav button,small,#info,label,footer){color:#ccc}.dark nav .sel{color:white;border-color:white}.dark .fresh{background:#482a2a}.dark .found{background:#21442e}.dark :is(td,th,.r){border-color:#555}.dark .warn{color:#ffb4a1}
</style>
<header><div><strong><svg viewBox="0 0 32 38" aria-hidden="true" fill="none" stroke-linecap="round"><path d="M7.5 20.8V8a5.5 5.5 0 0 1 11 0v12.8a8.6 8.6 0 1 1-11 0Z" stroke="#f4f4f4" stroke-width="2.4"/><path d="M13 13v15" stroke="#ff924a" stroke-width="3.6"/><circle cx="13" cy="27.5" r="4.8" fill="#ff924a"/><path d="M23 6h6m-6 6h3m-3 6h6" stroke="#ddd" stroke-width="2.2"/></svg>DS-controler</strong><small id="state">Łączenie…</small></div></header>
<main><nav><button class="sel" id="a">Sondy</button><button id="c">Kalibracja sond</button><button id="b">Połączenie</button><button id="g">Wejścia i wyjścia</button><button id="j">JSON i API</button><button id="p">Ustawienia</button><button id="z">Diagnostyka</button></nav>
<button hidden id="confirmIP" onclick="post('confirm')">Potwierdź nowy adres IP w ciągu 90 s</button>
<output id="msg" role="status"></output>
<section id="sensors"><div class="tools"><button id="identify">Identyfikuj sondy</button><button id="swap" disabled>Zamień sondy</button></div>
<div id="hint"></div><div id="warning"></div><div id="info"></div>
<input id="filter" type="search" placeholder="Szukaj po nazwie lub adresie 1-Wire"><div id="rows"><div class="r head"><span>Numer</span><span>Adres 1-Wire</span><span>Pomiar</span><span>Nazwa</span><span>Korekta °C</span><span></span></div></div>
<p><small id="note">N/A zwalnia numer. Nazwa może zawierać małe litery a–z, cyfry i znak _.</small></p></section>
<section id="lab" hidden>
<div class="block"><h3>Kalibracja sond</h3>
<p>Umieść sondy w tej samej wodzie i poczekaj na wyrównanie temperatur. Pomiar trwa 60 sekund.</p>
<label>Wzorzec<select id="reference"><option value="">Temperatura z termometru</option></select></label>
<label id="tempBox">Temperatura wzorcowa (°C)<input type="number" step="0.01" min="-55" max="125" id="target" required></label>
<div class="tools"><button id="cal">Rozpocznij kalibrację</button><button id="zero">Wyzeruj korekty</button></div>
<table><thead><tr><th><input type="checkbox" id="all" aria-label="Wszystkie"> Sonda</th><th id="rawLabel">Surowa °C</th><th>Obecna °C</th><th>Nowa °C</th></tr></thead><tbody id="calrows"></tbody></table>
<div class="tools"><button id="apply" disabled>Zastosuj korekty</button><small id="selection"></small></div></div>
<div class="block"><h3>Test stabilności magistrali 1-Wire</h3>
<p>100 cykli odczytu wszystkich podłączonych sond, co około sekundę.</p>
<button id="test">Rozpocznij test</button>
<table id="results" hidden><thead><tr><th>Sonda</th><th>OK</th><th>CRC</th><th>Brak</th><th>Wynik</th></tr></thead><tbody id="stats"></tbody></table></div>
<form id="curve"><h3>Kalibracja dwupunktowa</h3><small>Zaznacz jedną sondę w tabeli powyżej. Wpisz dwie pary odczytów w °C. Różnica surowych pomiarów musi wynosić przynajmniej 5 °C. Zapis zastępuje korektę. Wyzerowanie usuwa również krzywą.</small></form><div class="block" id="progress" hidden><div id="phase"></div><progress id="bar" max="100"></progress><button id="stop">Przerwij</button></div>
</section>
<section id="io" hidden><div class="block" id="mapping"></div><div id="channels"></div></section>
<section id="params" hidden><div class="block"><label>Motyw panelu<select id="theme"><option value="auto">Systemowy</option><option value="light">Jasny</option><option value="dark">Ciemny</option></select></label><small>Wybór jest zapamiętany w tej przeglądarce.</small></div><form id="general"></form><form id="access"></form><form id="reset"></form></section>
<section id="api" hidden><form id="permissions"></form><div class="block"><h3>Odczyt w sieci lokalnej</h3><a href="/api/temperatures" target="_blank">GET /api/temperatures</a><p><a href="/api/diagnostics" target="_blank">GET /api/diagnostics</a></p>
<small>Temperatury przypisanych sond w °C. Brak odczytu daje null. Wejścia i wyjścia znajdują się w io. Odczyt jest publiczny w LAN.</small>
<h3>Przełączenie wyjścia</h3>POST /api/relay<pre>Authorization: Bearer TOKEN
Content-Type: application/x-www-form-urlencoded

number=1&amp;state=0</pre>Numer 1–3, stan 0 lub 1. HTTP bez szyfrowania. Używaj w zaufanej sieci.</div></section>
<section id="diag" hidden><div class="block" id="report"></div><div class="block"><button onclick="post('sync')">Ponów MQTT Discovery</button> <button onclick="if(confirm('Uruchomić ponownie?'))post('restart')">Restart</button></div></section>
<section id="settings" hidden>
<form id="wifi" hidden><h3>Wi-Fi 2,4 GHz</h3>
<label>SSID<input list="ssids" name="ssid" required maxlength="32"></label><label>Hasło<input name="pass" type="password" maxlength="63"></label>
<button>Połącz</button> <button id="scan" type="button">Szukaj sieci</button><datalist id="ssids"></datalist></form>
<div class="block" id="details"></div>
<form id="network" hidden><h3>Sieć lokalna</h3>
<label>Nazwa mDNS bez .local<input name="host" required maxlength="32" pattern="[a-z0-9]+(-[a-z0-9]+)*"></label>
<small>Po zmianie otwórz nową nazwę z końcówką .local.</small><label>Nazwa urządzenia w HA<input name="device" maxlength="48" required></label><h3>Home Assistant · MQTT</h3>
<label>Adres brokera<input name="broker" maxlength="80" placeholder="192.168.1.10"></label>
<label>Port<input type="number" required name="port" min="1" max="65535"></label>
<label>Login<input name="user" maxlength="64" autocomplete="off"></label>
<label>Hasło MQTT<input name="pass" type="password" maxlength="96" autocomplete="new-password"></label>
<label><input name="clear" type="checkbox"> Usuń zapisane hasło</label>
<p><small>Po zmianie adresu lub portu wpisz hasło ponownie.</small></p>
<label><input type="checkbox" name="disable"> Wyłącz MQTT i usuń adres oraz hasło brokera</label>
<details><summary>Zaawansowane MQTT</summary><label>Prefiks tematów<input name="prefix" maxlength="64"></label><small>Puste pole wybiera unikalną nazwę z adresu MAC.</small><label><input type="checkbox" name="tls"> TLS</label><small>Włącz NTP i poczekaj na synchronizację. Użyj nazwy serwera zgodnej z certyfikatem i portu TLS, zwykle 8883.</small><label>Certyfikat CA w formacie PEM<textarea name="ca" rows="4" maxlength="3072"></textarea></label><small>Puste pole zachowa zapisany certyfikat.</small></details><button>Zapisz ustawienia</button><div id="result" role="status"></div></form><form id="ipForm" hidden></form></section>
<footer><span id="foot"></span><span>Autor: subribe@gmail.com</span></footer></main>
<template id="row"><div class="r">
<div class="pick"><input type="checkbox" aria-label="Do zamiany"><select aria-label="Numer sondy"></select></div><code></code><b></b>
<input class="name" maxlength="32" pattern="[a-z0-9_]+" placeholder="Nazwa sondy" aria-label="Nazwa sondy">
<input class="off" type="number" min="-10" max="10" step=".1" required aria-label="Korekta w °C">
<div class="act">
<button title="Zapisz" aria-label="Zapisz"><svg viewBox="0 0 24 24"><path fill="#1975bc" d="M2 2h16l4 4v16H2Z"/><path fill="#fff" d="M6 2h11v7H6zM5 13h14v8H5z"/><path fill="#195480" d="M13 3h3v5h-3zM7 15h10v1H7zm0 3h10v1H7z"/></svg></button>
<button title="Zwolnij numer" aria-label="Zwolnij numer"><svg viewBox="0 0 24 24"><path fill="#c63832" d="M4 7h16l-1 15H5zM2 3h7V1h6v2h7v3H2z"/><path stroke="white" stroke-width="1.6" d="M9 10v9m6-9v9"/></svg></button></div>
<span class="warn"></span></div></template>
<script>
const $=id=>document.getElementById(id), net=$('network'),wifi=$('wifi'),list=$('rows');
const edits=new Map();let data,busy=false,dirty=false,signature='',timer,init=true,reading=false;
let job={rows:[]},picked=new Set(),chosen=new Set(),baseline=null,epoch=0,netDirty=false;
const fmt=(v,n=1)=>v==null?'N/A':v.toFixed(n).replace('.',','), label=s=>s.name||s.id;
const rows=()=>data?.rows||[], find=id=>rows().find(x=>x.id===id);
const tabs={a:'sensors',b:'settings',c:'lab',g:'io',j:'api',p:'params',z:'diag'};
function tab(key){
 for(let k in tabs){$(tabs[k]).hidden=k!==key;$(k).className=k===key?'sel':''}
 if(key==='c')poll();
}
for(let k in tabs)$(k).onclick=()=>tab(k);
function say(s,error=false){
 $('msg').textContent=s;$('msg').className=error?'error':'';
 clearTimeout(timer);timer=setTimeout(()=>$('msg').textContent='',error?5000:3000)
}
async function post(action,values={}){
 if(busy||!data)return;
 busy=true;epoch++;
 const body=new URLSearchParams(values);
 body.set('action',action);body.set('token',data.token);body.set('rev',data.rev);
 const testing=action==='network',btn=net.querySelector('button'),res=$('result');
 if(testing){btn.disabled=true;res.textContent=values.has('disable')?'Zapisywanie…':'Sprawdzam połączenie z brokerem…'}
 try{
  let r=await fetch('/save',{method:'POST',body}), text=await r.text();
  say(text,!r.ok);if(testing)res.textContent=text;
  if(r.ok){
   if(['general','api','network','reset','channel','access','ip'].includes(action))options=null;
   if(text==='Restart'){setTimeout(()=>location.reload(),4200)}
   if(action==='slot')edits.delete(values.id);
   if(action==='reset'){edits.clear();picked.clear();chosen.clear();init=true}
   if(action==='swap')picked.clear();
   if(testing){net.elements.pass.value='';net.elements.clear.checked=false;net.elements.disable.checked=false;init=true;netDirty=false}
   if(action==='wifi')wifi.elements.pass.value='';
   if(action==='cal'||action==='test'){$('progress').hidden=false;$('progress').scrollIntoView({block:'nearest'})}
   dirty=false;signature='';
  }
 }catch{say('Brak odpowiedzi modułu. Sprawdź ustawienia.',true)}
 finally{btn.disabled=false;busy=false;poll()}
}
wifi.onsubmit=e=>{e.preventDefault();post('wifi',new FormData(wifi))};
net.oninput=e=>{if(e.target.name==='broker')net.elements.disable.checked=!e.target.value;netDirty=true;$('result').textContent=''};
net.onsubmit=e=>{e.preventDefault();post('network',new FormData(net))};
function picks(){
 for(let box of list.querySelectorAll('.pick input')){
  let id=box.closest('.r').dataset.id;box.checked=picked.has(id);box.disabled=!box.checked&&picked.size>=2;
 }
 $('swap').disabled=picked.size!==2||![...picked].some(id=>find(id)?.n)||!!data.job||!!edits.size;
}
$('swap').onclick=()=>{
 let [a,b]=picked;if(confirm('Zamienić sondy '+a+' i '+b+'? Nazwy i numery pozostaną na miejscu.'))post('swap',{a,b})
};
$('identify').onclick=()=>{
 baseline=baseline?null:new Map(rows().filter(x=>x.t!=null).map(x=>[x.id,x.t-x.offset]));
 $('identify').textContent=baseline?'Zakończ identyfikację':'Identyfikuj sondy';highlight()
};
function highlight(){
 let change=rows().filter(x=>baseline?.has(x.id)&&x.t!=null).map(x=>[x.id,x.t-x.offset-baseline.get(x.id)]).sort((a,b)=>Math.abs(b[1])-Math.abs(a[1]));
 let best=change[0],ok=best&&Math.abs(best[1])>=0.5&&Math.abs(best[1])-Math.abs(change[1]?.[1]||0)>=0.2;
 $('hint').textContent=!baseline?'':ok?'Największa zmiana: '+label(find(best[0]))+' ('+fmt(best[1])+' °C)':'Ogrzej lub schłodź jedną sondę o co najmniej 0,5 °C.';
 for(let r of list.querySelectorAll('[data-id]'))r.classList.toggle('found',!!ok&&r.dataset.id===best[0]);
}
function draw(items){
 list.querySelectorAll('[data-id]').forEach(r=>r.remove());
 for(let id of picked)if(!find(id))picked.delete(id);
 for(const s of items){
  let r=$('row').content.firstElementChild.cloneNode(true),sel=r.querySelector('select'),name=r.querySelector('.name'),off=r.querySelector('.off'),box=r.querySelector('.pick input'),[save,del]=r.querySelectorAll('button');
  r.dataset.id=s.id;r.classList.toggle('fresh',!s.n);r.querySelector('code').textContent=s.id+' · '+(s.bus||'–');
  const memo=document.createElement('input');memo.className='memo';memo.placeholder='Notatka montażowa · do 80 bajtów';memo.maxLength=80;r.append(memo);
  box.onchange=()=>{if(box.checked)picked.add(s.id);else picked.delete(s.id);picks()};
  for(let i=0;i<=data.limit;i++){let o=new Option(i?String(i).padStart(2,'0'):'N/A',i);o.disabled=!!i&&i!==s.n&&items.some(x=>x.n===i);sel.add(o)}
  let e=edits.get(s.id)||s;sel.value=sel.options[e.n].disabled?s.n:e.n;name.value=e.name;off.value=e.offset;memo.value=e.note||'';memo.oninput=edit;
  function validate(){
   let n=+sel.value;name.required=!!n;
   let other=items.find(x=>x.n&&x.id!==s.id&&x.name===name.value);
   r.querySelector('.warn').textContent=n&&other?'Nazwa jest już używana przez sondę nr '+other.n+'.':n&&!name.validity.valid?'Wpisz nazwę (a–z, 0–9, _).':'';
   save.disabled=!!data.job||(n?(!name.validity.valid||!off.validity.valid||!!other):!s.n);del.disabled=!s.n||!!data.job;
  }
  function edit(){
   name.value=name.value.toLowerCase();dirty=true;edits.set(s.id,{n:+sel.value,name:name.value,offset:off.value,note:memo.value});validate();picks()
  }
  name.oninput=off.oninput=edit;
  sel.onchange=()=>{if(+sel.value&&!name.value)name.value='sonda_'+sel.selectedOptions[0].text;edit()};
  validate();
  save.onclick=()=>post('slot',{id:s.id,n:sel.value,name:name.value,offset:off.value,note:memo.value});
  del.onclick=()=>{if(confirm('Zwolnić numer '+s.n+' i usunąć encję z HA?'))post('slot',{id:s.id,n:0})};
  list.append(r);
 }
 picks();
}
function cell(tr,value){let td=tr.insertCell();td.textContent=value;return td}
function refreshLab(){
 let active=!!data.job,cal=job.mode===1&&job.done,ref=$('reference'),refId=ref.value;
 const options=rows().filter(s=>s.t!=null);
 let ids=JSON.stringify(options.map(x=>[x.id,x.name]));
 if(ref.dataset.ids!==ids){
  ref.dataset.ids=ids;ref.length=1;
  for(let s of options)ref.add(new Option(label(s),s.id));
  ref.value=options.some(x=>x.id===refId)?refId:'';
 }
 const stats=new Map(job.rows.map(x=>[x[0],x]));
 const mean=id=>{let v=stats.get(id);return v&&v[1]===job.rounds&&job.rounds?v[3]:null};
 let target=$('target').validity.valid?+$('target').value:null;
 if(ref.value)target=mean(ref.value)==null?null:mean(ref.value)*(find(ref.value).gain??1)+(find(ref.value).bias??0)+find(ref.value).offset;
 $('tempBox').hidden=!!ref.value;
 $('rawLabel').textContent=cal?'Średnia °C':'Surowa °C';
 let good=true;
 $('calrows').replaceChildren();
 for(let id of chosen)if(!find(id))chosen.delete(id);
 for(let s of rows()){
  let tr=$('calrows').insertRow(),td=cell(tr,label(s)),cb=document.createElement('input');cb.type='checkbox';cb.checked=chosen.has(s.id);cb.setAttribute('aria-label',label(s));
  cb.onchange=()=>{if(cb.checked)chosen.add(s.id);else chosen.delete(s.id);refreshLab()};td.prepend(cb);
  let base=cal?mean(s.id):s.raw,raw=base==null?null:base*(s.gain??1)+(s.bias??0);
  let delta=cal&&target!=null&&raw!=null&&s.t!=null?target-raw:null;
  let off=delta==null?null:Math.sign(delta)*Math.round(Math.abs(delta)*10)/10;
  if(cb.checked&&(off==null||Math.abs(off)>10))good=false;
  cell(tr,fmt(base,2));cell(tr,fmt(s.offset));cell(tr,off==null?'—':fmt(off));
 }
 $('selection').textContent='Zaznaczono: '+chosen.size+(cal&&!good?' · Sprawdź wzorzec, kompletność odczytów i zakres ±10 °C.':'');
 $('apply').disabled=active||!cal||!chosen.size||!good;
 $('zero').disabled=active||!chosen.size;
 $('all').checked=!!rows().length&&chosen.size===rows().length;
 $('cal').disabled=$('test').disabled=active||!options.length;
 $('progress').hidden=!(active||job.mode);$('stop').hidden=!active;
 let testing=job.mode===2;
 $('phase').textContent=(testing?'Test magistrali · ':'Kalibracja · ')+(job.done?'zakończono':testing?job.rounds+' / 100':Math.min(60,job.elapsed||0)+' / 60 s');
 $('bar').value=job.done?100:testing?job.rounds:(job.elapsed||0)*100/60;
 $('results').hidden=!testing;$('stats').replaceChildren();
 if(testing)for(let [id,ok,crc] of job.rows){
  let tr=$('stats').insertRow();cell(tr,find(id)?.name||id);cell(tr,ok);cell(tr,crc);cell(tr,job.rounds-ok-crc);cell(tr,job.rounds?Math.round(ok*100/job.rounds)+'%':'—')
 }
}
$('all').onchange=()=>{chosen=new Set($('all').checked?rows().map(x=>x.id):[]);refreshLab()};
$('reference').onchange=$('target').oninput=refreshLab;
for(let k of ['cal','test','stop'])$(k).onclick=()=>post(k);
$('zero').onclick=()=>{if(confirm('Wyzerować zaznaczone korekty?'))post('zero',{ids:[...chosen].join('')})};
$('apply').onclick=()=>post('apply',{ids:[...chosen].join(''),ref:$('reference').value,target:$('target').value,job:job.id});
async function poll(){
 if(busy||reading)return;reading=true;let mark=epoch;
 try{
 let response=await fetch('/data',{cache:'no-store'});if(!response.ok){$('state').textContent='HTTP '+response.status;return}
 let d=await response.json(), lab=!$('lab').hidden;
 let nextJob=lab?await (await fetch('/job',{cache:'no-store'})).json():null;
 if(busy||mark!==epoch)return;
 if(data&&(dirty||netDirty)&&(data.rev!==d.rev||data.token!==d.token)&&!init&&signature){say('Odśwież stronę przed zapisem.',true);return}
 if(init||!data||d.ap!==data.ap){
   if(d.ap)tab('b');
   wifi.hidden=!d.ap;net.hidden=d.ap;
   if(!d.ap){net.elements.disable.checked=!d.broker;for(let k of ['host','broker','user','port'])net.elements[k].value=d[k];net.elements.pass.placeholder=d.secret?'Zapisane • puste zachowa hasło':''}
   init=false
 }
 data=d;
 for(let k in tabs)$(k).hidden=d.ap&&k!=='b';
 $('ipForm').hidden=d.ap;$('confirmIP').hidden=!d.trialIP;
 if(!d.ap){if(!options){let res=await fetch('/options');if(!res.ok)throw Error();options=await res.json();render(options)}live(d)}
 wifi.querySelector('button').disabled=d.trial;
 $('state').textContent=d.ap?'Hotspot':('Wi-Fi '+d.rssi+' dBm · MQTT '+(d.mqtt?'OK':d.broker?'błąd '+d.err:'wył.'));
 $('details').textContent=d.ap?(d.msg||'Po połączeniu otwórz http://ds-controler.local w domowej sieci Wi-Fi.'):(d.ssid+' · '+d.ip+' · '+d.host+'.local — BOOT przez 10 s usuwa Wi-Fi, hasło panelu i token sterowania. Zachowuje sondy.');
 $('foot').textContent=d.ip+'  ·  '+Math.floor(d.up/3600)+' h '+Math.floor(d.up/60%60)+' min  ·  Rozłączenia: '+d.lost;
 let items=d.rows,sig=JSON.stringify([d.job,d.limit,items.map(s=>[s.id,s.n,s.name,s.offset,s.note,s.bus])]);
 $('info').textContent='Odczyty: '+items.filter(s=>s.t!=null).length+'   /   Przypisane: '+items.filter(s=>s.n).length+' z '+d.limit+(items.length?'':' · Nie wykryto sond');
 $('warning').textContent=d.over?'Przekroczono limit sond! Wykryto '+d.total+' sond. Maksymalna obsługiwana liczba to '+d.limit+'.':'';
 if(signature!==sig){draw(items);signature=sig;dirty=edits.size>0}
 for(let r of list.querySelectorAll('[data-id]')){
 let s=find(r.dataset.id);r.querySelector('b').textContent=s&&s.t!=null?fmt(s.t)+' °C':'N/A'}
 filterRows();highlight();if(nextJob){job=nextJob;refreshLab()}
 }catch(err){$('state').textContent=err instanceof SyntaxError?'Błąd JSON':'Brak połączenia'}finally{reading=false}
}
const theme=$('theme'),pref=matchMedia('(prefers-color-scheme:dark)');
function color(){document.documentElement.classList.toggle('dark',theme.value==='dark'||(theme.value==='auto'&&pref.matches))}
try{theme.value=localStorage.getItem('theme')||'auto'}catch{}
theme.onchange=()=>{color();try{localStorage.setItem('theme',theme.value)}catch{}};pref.onchange=color;color();
let options=null;
function filterRows(){
 let q=$('filter').value.toLowerCase();
 for(let r of list.querySelectorAll('[data-id]'))r.hidden=!(r.dataset.id+' '+r.querySelector('.name').value).toLowerCase().includes(q)
}
$('filter').oninput=filterRows;
$('scan').onclick=async()=>{
 let btn=$('scan');btn.disabled=true;
 try{for(let i=0;i<16;i++){
 let r=await fetch('/scan');if(r.status===200){
 $('ssids').replaceChildren(...(await r.json()).map(x=>new Option(x,x)));
 wifi.elements.ssid.focus();say('Wybierz sieć z listy SSID');return}
 await new Promise(resolve=>setTimeout(resolve,700))
 }say('Skanowanie nie powiodło się',true)}finally{btn.disabled=false}
};
function add(parent,tag,text){
 let element=document.createElement(tag);parent.append(element);if(text!=null)element.textContent=text;return element
}
function line(form,key,labelText,value,type='text',help=''){
 let l=add(form,'label',labelText),menu=Array.isArray(type)&&Array.isArray(type[0]);
 let e=add(l,menu?'select':'input');e.name=key;
 if(menu)for(let [n,label] of type)e.add(new Option(label,n));
 else if(type===true){e.type='checkbox';e.checked=!!value;l.prepend(e)}
 else if(typeof type==='object'){e.type='number';[e.min,e.max,e.step]=type;e.required=true}
 else e.type=type;
 if(type!==true)e.value=value??'';
 if(help)add(form,'small',help);return e
}
function submit(f,action,ask='',label='Zapisz'){
 add(f,'button',label);
 f.onsubmit=e=>{e.preventDefault();if(!ask||confirm(ask))post(action,new FormData(e.currentTarget))}
}
function form(id,title){
 let f=$(id);f.replaceChildren();add(f,'h3',title);return f
}
const pins=[0,1,3,4,5,6,7,10],channelName=i=>['Przekaźnik','ADC','Wejście'][Math.floor(i/3)]+' '+(1+i%3);
function render(o){
 for(let k of ['device','prefix'])net.elements[k].value=o[k];
 net.elements.tls.checked=o.tls;net.elements.ca.value='';
 let used=[...o.pins,...o.channels.map(r=>r.pin)];
 function gpio(curr,adc=false){
 return [[-1,'Wyłączony'],...pins.filter(p=>(!adc||p<4)&&(p===curr||!used.includes(p))).map(p=>[p,'GPIO '+p])]
 }
 $('mapping').textContent=pins.map(p=>{let i=used.indexOf(p);return 'GPIO '+p+' · '+(i<0?'wolny':i<3?'1-Wire '+(i+1):channelName(i-3))}).join('   /   ');
 let f=form('general','Magistrale i pomiary');
 o.pins.forEach((v,i)=>line(f,'bus'+i,'1-Wire '+(i+1),v,gpio(v),'Osobny rezystor 4,7 kΩ między DATA i 3V3.'));
 f.onchange=()=>{
 let menus=[...f.querySelectorAll('select')];for(let m of menus)for(let a of m.options)a.disabled=a.value!='-1'&&menus.some(n=>n!==m&&n.value===a.value)
 };
 line(f,'large','Zwiększ limit do 50 sond (standardowo 25)',data.limit===50,true,'Łącznie na wszystkich liniach. Więcej sond może zakłócać komunikację i wymagać osobnego zasilania.');
 line(f,'period','Odczyt co [s]',o.period,[2,60,1],'Czas między cyklami pomiarowymi.');
 line(f,'pub','Publikacja MQTT [s]',o.pub,[2,300,1],'Najkrótszy odstęp między zwykłymi publikacjami temperatur.');
 line(f,'dead','Próg zmiany [°C]',o.dead,[0,10,0.01],'0 wysyła każdy zaplanowany pomiar. Przy większym progu moduł okresowo ponawia również niezmienione dane.');
 line(f,'led','Dioda stanu',o.led,true,'Krótki błysk co 5 s po połączeniu.');
 line(f,'ntp','Synchronizuj zegar',o.ntp,true,'Wymagana dla TLS.');
 line(f,'clockHost','Serwer NTP',o.clockHost);
 submit(f,'general','Zmiana GPIO lub zegara uruchomi moduł ponownie. Zapisać?');
 f=form('access','Hasło panelu i przekaźników');
 let pass=line(f,'admin','Nowe hasło','','password',(o.admin?'Hasło ustawione. ':'')+'Login admin. 10–64 bajty. Zmiana wyłącza sterowanie API i usuwa token. MQTT korzysta z uprawnień brokera.');
 pass.minLength=10;pass.maxLength=64;pass.required=true;pass.autocomplete='new-password';submit(f,'access','Zmienić hasło i zrestartować?');
 f=form('reset','Przywróć ustawienia');
 line(f,'section','Zakres','api',[['api','API'],['mqtt','MQTT'],['general','Magistrale i pomiary'],['sensors','Sondy i kalibracja'],['io','Kanały i liczniki'],['all','Całe urządzenie']],'Wybrana konfiguracja zostanie usunięta. Pełny reset przywróci hotspot.');
 submit(f,'reset','Usunąć wybrane ustawienia?','Przywróć');
 f=form('permissions','JSON i API');
 line(f,'api','Odczyt bez uwierzytelnienia w LAN',o.api,true,'Odznacz, aby wyłączyć obydwa adresy GET.');
 line(f,'control','Pozwól sterować przekaźnikami',o.control,true,'Niezależne od odczytu. Wymaga hasła administratora. Wyłączenie usuwa token.');
 let token=line(f,'bearer','Token Bearer','','password','Wpisz losowy ciąg 24–64 znaków ASCII. Puste pole zachowuje obecny token.');token.autocomplete='new-password';token.minLength=24;token.maxLength=64;submit(f,'api');
 f=form('ipForm','Adresacja IPv4');
 ['addr','mask','gateway','dns'].forEach((k,i)=>line(f,k,['IP','Maska','Brama','DNS'][i],o[k],'text',i?'':'Puste IP oznacza DHCP. Nowy adres potwierdź w panelu w ciągu 90 s lub nastąpi powrót.'));
 submit(f,'ip','Zmienić adres?');
 $('channels').replaceChildren();
 o.channels.forEach((r,i)=>{
 let f=add($('channels'),'form'),h=add(f,'h3',channelName(i)+' · '+(r.pin<0?'wył.':r.name)),val=add(h,'span');val.id='v'+i;
 if(i<3&&r.pin>=0)for(let n of [0,1]){let b=add(f,'button',n?'Włącz':'Wyłącz');b.type='button';b.onclick=()=>post('relay',{i,state:n})}
 if(i>=6&&r.pin>=0&&r.counter){let b=add(f,'button','Ustaw licznik');b.type='button';b.onclick=()=>{let value=prompt('Stan początkowy',0);if(value!==null)post('count',{i:i-6,value})}}
 let box=add(f,'details');add(box,'summary','Konfiguracja');
 line(box,'i','',i,'hidden');
 let pin=line(box,'pin','GPIO',r.pin,gpio(r.pin,i>=3&&i<6),i<3?'Najpierw ustaw hasło panelu. Użyj sterownika z wejściem 3,3 V.':i<6?'ADC1 · GPIO 0, 1, 3. Surowa wartość 0–4095.':'Wejście z wewnętrznym podciąganiem. Styk do GND.');
 let name=line(box,'name','Nazwa',r.name||['relay','adc','input'][Math.floor(i/3)]+'_'+(1+i%3),'text','Unikalna wśród kanałów. Małe litery, cyfry i _.');name.pattern='[a-z0-9_]+';name.maxLength=32;name.required=true;
 if(i<3||i>=6)line(box,'invert','Aktywacja stanem LOW',r.invert,true,'Odznaczone oznacza HIGH. Nie zmienia zbocza licznika.');
 if(i<3){
 line(box,'boot','Po starcie',r.boot,[[0,'Wyłącz'],[1,'Włącz'],[2,'Odtwórz zapisany stan']],'Stan odtwarzania zapisywany co 60 s po zmianie.');
 line(box,'delayS','Opóźnienie startu [s]',r.delayS,[0,60,1],'Do tego czasu wyjście jest nieaktywne.');
 line(box,'fail','Po utracie MQTT',r.fail,[[0,'Pozostaw'],[1,'Wyłącz'],[2,'Włącz']],'Działa po skonfigurowaniu brokera.');
 line(box,'wait','Czas oczekiwania [s]',r.wait,[1,3600,1],'Po tym czasie jednorazowo zastosuj wybraną reakcję.');
 line(box,'pulse','Impuls [ms]',r.pulse,[0,60000,1],'0 oznacza pracę ciągłą. Dla 100–60000 ustaw start wyłączony i bez włączania przy awarii MQTT. Czas przybliżony.');
 }else if(i>=6){
 line(box,'counter','Licz impulsy',r.counter,true,'Zastępuje encję binarną licznikiem. Stan zapisywany co minutę.');
 line(box,'fall','Zbocze opadające',r.fall,true,'Odznacz dla narastającego.');
 line(box,'deb','Filtr drgań [ms]',r.deb,[0,1000,1],'Minimalny odstęp impulsów lub czas stabilnego stanu.');
 }
 submit(box,'channel','Zmiana kanału zrestartuje urządzenie. Kontynuować?');f.onsubmit=box.onsubmit;box.onsubmit=null
 })
}
const curve=$('curve');
['x','u','y','v'].forEach((k,i)=>line(curve,k,['Surowa 1','Wzorzec 1','Surowa 2','Wzorzec 2'][i],'',[-55,125,0.01]));
add(curve,'button','Zapisz krzywą');
curve.onsubmit=e=>{e.preventDefault();if(chosen.size!==1)return say('Zaznacz jedną sondę',true);let v=new FormData(curve);v.set('id',[...chosen][0]);post('curve',v)};
function live(d){
 for(let [i,v] of Object.entries(d.io||{}))$('v'+i).textContent=' · '+(i<3?(v?'ON':'OFF')+' / '+d.source[i]:v);
 let report=$('report');report.replaceChildren();
 add(report,'h3','ESP32-C3 · '+d.mac);
 add(report,'p','WDT '+(d.wdt?'OK':'OFF')+' · reset '+d.reset+' · RAM wolna '+d.heap+' B · program '+d.flash+' B · cykl '+d.cycle+' · połączenia MQTT '+d.connections);
 add(report,'p','Zegar '+(d.time>1700000000?new Date(d.time*1000).toLocaleString():'brak synchronizacji'));
 add(report,'p',d.buses.map((b,i)=>'1-Wire '+(i+1)+' · '+['wył.','OK','pusta','stan niski'][b]).join(' / '));
 let t=add(report,'table'),h=t.insertRow();for(let x of ['Sonda','Linia','Surowa °C','OK','Błędy','CRC','Wiek [s]'])add(h,'th',x);
 for(let s of d.rows){let tr=t.insertRow();for(let x of [label(s)+(s.dup?' · duplikat':''),s.bus,fmt(s.raw,2),s.ok,s.errors,s.crc,s.age])cell(tr,x??'—')}
}

window.addEventListener('beforeunload',event=>{if(edits.size||netDirty){event.preventDefault();event.returnValue=''}});
poll();setInterval(poll,2000)

</script></html>)DSHTML";

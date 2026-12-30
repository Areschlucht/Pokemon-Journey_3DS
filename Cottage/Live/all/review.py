import json,io,base64
from PIL import Image
r,a=json.load(open('data.json'));m=json.load(open('matches.json'))
def pic(i):
 im=Image.frombytes('RGB',(240,160),open('/tmp/teststore%d_1.rgb'%i,'rb').read(),'raw','BGR;16',512)
 f=io.BytesIO();im.save(f,'PNG');return 'data:image/png;base64,'+base64.b64encode(f.getvalue()).decode()
for item in r:
 style,n,k,x,y,*_=item
 if style=='Window':item.append(pic(0))
 elif style in ['Center','Mart']:item.append(pic(next(i for i,t in enumerate(m,1) if t[0]==k and t[1]==x and t[3]==int(style=='Mart'))))
 else:item.append('')
html='''<!doctype html><meta charset=utf-8><title>Journey / Buildings</title><meta name=viewport content="width=device-width, initial-scale=1"><style>
body{background:#121625;color:#fff4ed;margin:3vw auto;max-width:1120px;padding:12px;font:16px system-ui}h1{font-size:32px;margin:6px 0}article{background:#202940;border-radius:12px;padding:14px;margin:12px 0}small,b{color:#7fe8cf}section{display:flex;flex-wrap:wrap;justify-content:space-evenly;align-items:center}figure{margin:8px;text-align:center}img{image-rendering:pixelated;max-width:100%}figcaption,p{color:#bcc8df;line-height:1.55}input,button,select{background:#283651;color:#fff;border:1px solid #57688d;border-radius:5px;padding:9px;font:inherit;margin:4px}button{cursor:pointer}summary{cursor:pointer;color:#ffbbcc}nav{background:#121625;position:sticky;top:0;padding:6px}button:disabled{opacity:.45}</style>
<small>JOURNEY  /  EXTERIOR REVIEW</small><h1>Buildings across the maps</h1>
<p>54 placements have new meshes. Check the original artwork, front and side views, and the in-map render below each model. The draft tab includes unverified footprints, alternate layouts and rough shapes. Those previews do not replace existing models in the game.</p>
<nav><select id="group"><option>New meshes</option><option>Window</option><option>Center</option><option>Mart</option><option>Drafts</option></select><input id="q" placeholder="Town or layout number"><button id="prev">←</button><span id="status"></span><button id="next">→</button></nav><main></main><script>
const [rows,imgs]=DATA;
const el=id=>document.getElementById(id);let start=0;
function draw(){const g=el("group").value,search=el("q").value.toLowerCase(),items=rows.filter(([t,n,k,x,y,key,addr,p])=>(g=="New meshes"?!!p:g=="Drafts"?!p:t==g)&&(n+" "+k+" "+key).toLowerCase().includes(search)).sort((a,b)=>(b[0]=="Window")-(a[0]=="Window"));
el("status").textContent=items.length?(start+1)+" – "+Math.min(start+6,items.length)+" of "+items.length:"No matches";el("prev").disabled=!start;el("next").disabled=start+6>=items.length;
document.querySelector("main").innerHTML=items.slice(start,start+6).map(([t,n,k,x,y,key,addr,p])=>'<article><b>'+n+' · '+(t=="Window"?"Two-window cottage":t)+'</b> &nbsp; '+k+' / '+x+', '+y+' &nbsp; <small>'+key+'</small><section>'+imgs[key].map((src,i)=>'<figure><img src="'+src+'" onload="this.width=this.naturalWidth*2"><figcaption>'+["Source texture","Front","Left","Right"][i]+'</figcaption></figure>').join('')+'</section>'+(p?'<details><summary>View on the map</summary><img width="480" src="'+p+'"></details>':'')+'</article>').join("");scrollTo(0,0)}
el("group").onchange=el("q").oninput=()=>{start=0;draw()};el("prev").onclick=()=>{start-=6;draw()};el("next").onclick=()=>{start+=6;draw()};draw()</script>'''
open('/workspace/Buildings.html','w').write(html.replace('DATA',json.dumps([r,a])))

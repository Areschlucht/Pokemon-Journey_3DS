import json,html,io,base64
from PIL import Image
from pathlib import Path
rows=json.load(open('/dev/shm/rows.json'))
def frame(i,j):return Image.frombytes('RGB',(240,160),open('/dev/shm/site%d_%d.rgb'%(i,j),'rb').read(),'raw','BGR;16',512)
def data(im):
 buf=io.BytesIO();im.save(buf,'PNG');return 'data:image/png;base64,'+base64.b64encode(buf.getvalue()).decode()
with open('/dev/shm/Exteriors.html','w') as f:
 f.write("""<!doctype html><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>Journey • Exterior review</title>
<style>body{margin:auto;max-width:1090px;background:#171224;color:#fff4fb;font:16px system-ui;padding:20px}header{position:sticky;top:0;background:#171224;padding:12px 0}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,440px),1fr));gap:16px}article{background:#30243c;border-radius:12px;padding:14px}img{width:100%;image-rendering:pixelated}input{font:inherit;padding:10px;border-radius:6px;border:0;width:min(78%,390px)}b{color:#ff93c4}small{display:block;color:#d1bdd9;margin:6px 0}</style>
<h1>Journey  /  Exterior review</h1><p>256 new placements • Renderer captures without players. Search by town, building type, layout number or site number. Tall structures have a second view above the entrance.</p>
<header><input placeholder="Find a building" oninput="let count=0;for(let a of document.querySelectorAll('article')){a.hidden=!a.textContent.toLowerCase().includes(this.value.toLowerCase());if(!a.hidden)count++}document.querySelector('output').textContent=count"> &nbsp; <output>256</output> sites</header><main>""")
 for i,(name,style,n,x,y,w,h) in enumerate(rows):
  f.write(f'<article><b>#{i+1:03} · {html.escape(name)}</b><small>{style} · Layout {n} · Tile {x}, {y}</small><img loading="lazy" src="{data(frame(i,0))}">')
  if h>=8:f.write(f'<details><summary>Upper floors</summary><img loading="lazy" src="{data(frame(i,3))}"></details>')
  f.write('</article>')
 f.write('</main>')
o=Image.new('RGB',(736,328),'#231629')
for k,i in enumerate([0,5,45,61,92,255]):o.paste(frame(i,0),((k%3)*248,(k//3)*168))
o.save('/workspace/District.png')

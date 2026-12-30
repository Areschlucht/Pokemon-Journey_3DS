palettes.update({struct.unpack_from("<H",r,j+4)[0]:ptr(j) for j in range(0xcdf300,0xcdf838,8) if 0<ptr(j)<len(r)-32})
# Called by people.py while the sprite file is open.
def trainer_text(p):
 if not 0<p<len(r):return []
 raw=r[p:p+900].split(b'\xff')[0]
 raw=raw.split(b"\xfc")[0].replace(b"\xfd\x01",bytes([0xd3,0xe3,0xe9]))
 raw=raw.replace(b"\xfd\x06",bytes(next(k for k,v in chars.items() if v==c) for c in "Terry"))
 s=''.join(chars.get(n,'?') for n in raw)
 lines=textwrap.wrap(' '.join(s.split()),26)
 return [(a,lines[i+1] if i+1<len(lines) else '') for i,a in enumerate(lines) if i%2==0]
exec(open("leaders.py").read())
duels=[];rosters={};trainer_species=set()
for where,a,t,g,x,y in candidates:
 tid=struct.unpack_from('<H',r,t+3)[0]
 base=0xb66458+52*tid
 p=ptr(base-20)
 count=(r[base+2]>>3)&7
 name=''.join(chars.get(n,'?') for n in r[base+4:base+17].split(b'\xff')[0]).strip().replace(' ? ',' + ')
 if not 1<=count<=6 or not 0<p<len(r)-36*count or not name:continue
 team=[(struct.unpack_from('<H',r,j+20)[0],r[j+26]) for j in range(p,p+36*count,36)]
 if not all(0<n<1550 and 1<=lv<=100 for n,lv in team):continue
 pic=sprite(g)
 if pic is None:continue
 intro=trainer_text(ptr(t+5));outro=trainer_text(ptr(t+9))
 if tid in bossText:
  intro=trainer_text(bossText[tid][0])
  badge=bossText[tid][1]
  if badge:outro.append(("Gym cleared",badge+" Badge"))
 if not intro or not outro:continue
 sight=min(8,r[a+14])
 start=len(pages);pages.extend(intro);stop=len(pages);pages.extend(outro)
 actors.append((where,x,y,start,stop,pic,{7:0,8:1,9:3,10:2}.get(r[a+9],1)))
 duels.append((len(actors)-1,tid,stop,len(pages),sight if r[a+9] in (7,8,9,10) else 0,int(r[t+1]==37)))
 assert ptr(base-72)-p==count*36
 rosters[tid]=(name,[(n,level,struct.unpack_from('<4H',r,p+36*i+12)) for i,(n,level) in enumerate(team)])

 trainer_species.update(n for n,lv in team)
# Champion variants share a victory flag, but not a team.
for tid in (339,340):
 base=0xb66458+52*tid
 p=ptr(base-20)
 assert (r[base+2]>>3)&7==6
 team=[(struct.unpack_from('<H',r,j+20)[0],r[j+26],struct.unpack_from('<4H',r,j+12)) for j in range(p,p+216,36)]
 rosters[tid]=('Terry',team)
 trainer_species.update(n for n,lv,ms in team)
repeats={}
for tid,(a,b) in repeatText.items():
 start=len(pages);pages.extend(trainer_text(a));second=len(pages);pages.extend(trainer_text(b))
 repeats[tid]=(start,second,len(pages))
welcome=len(pages)
pages.extend([("Welcome! Your adventure","starts right here."),("Choose your partner and","explore Kanto!")])
actors.append((256,6,3,welcome,len(pages),sprite(293),1))
duels.append((len(actors)-1,0,0,0,0,0))
locked=len(pages)
pages.extend([("Come back with all","eight badges."),("Defeat the previous","League member first.")])
pages.extend([("Only trash here.",""),("First switch on!","Try an adjacent bin."),("Wrong switch!","The locks reset."),("Both switches on!","The barrier is down.")])
hall=len(pages)
pages.extend([("Congratulations, Champion!","The Hall of Fame awaits!"),("Your team made history.","Ferries at Vermilion!")])
actors.append((85,5,4,hall,len(pages),sprite(293),1))
duels.append((len(actors)-1,0,0,0,0,0))
print('trainers' ,len(duels),len(rosters),max(rosters),list(rosters.items())[:5])
json.dump(sorted(trainer_species),open('trainers.json','w'))
with open('duels.h','w') as f:
 print('static const struct RematchText{int first,second,end;} leaderLines[321]={',file=f)
 for tid,(a,b,c) in repeats.items():print('[%d]={%d,%d,%d},'%(tid,a,b,c),file=f)
 print('};',file=f)
 print('#define WELCOME_PAGE',welcome,file=f)
 print('#define LOCK_PAGE',locked,file=f)
 print('static const struct Rival {const char*name;int count;struct Member{int n,level,move[4];} team[6];} rivals[]={',file=f)
 for tid,(name,team) in rosters.items():
  print('[%d]={%s,%d,{'%(tid,json.dumps(name),len(team))+','.join('{%d,%d,{%d,%d,%d,%d}}'%((n,lv)+moves) for n,lv,moves in team)+'}},',file=f)
 print('};\nstatic const struct Duel {int tid,after,end,sight,pair;} duels[]={',file=f)
 for d in duels:print('[%d]={%d,%d,%d,%d,%d},'%d,file=f)
 print('};',file=f)

json.dump(sorted({m for name,team in rosters.values() for _,_,ms in team for m in ms if 0<m<1000}),open('rivalmoves.json','w'))

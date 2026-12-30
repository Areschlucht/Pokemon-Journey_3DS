// Journey's first species ability. No alternate or hidden slot roll yet.
static Mon*unit(int i);
static int ability(const Mon*m){return primaryAbility[m->n];}
static const char*abilityName(int a){
 switch(a){
 case 3:return "Speed Boost";case 5:return "Sturdy";case 7:return "Limber";
 case 9:return "Static";case 10:return "Volt Absorb";case 11:return "Water Absorb";
 case 14:return "Compound Eyes";case 15:return "Insomnia";case 17:return "Immunity";
 case 18:return "Flash Fire";case 19:return "Shield Dust";case 22:return "Intimidate";
 case 24:return "Rough Skin";case 25:return "Wonder Guard";case 26:return "Levitate";
 case 28:return "Synchronize";case 29:return "Clear Body";case 30:return "Natural Cure";
 case 31:return "Lightning Rod";case 34:return "Chlorophyll";case 35:return "Illuminate";
 case 37:return "Huge Power";case 38:return "Poison Point";case 39:return "Inner Focus";
 case 40:return "Magma Armor";case 41:return "Water Veil";case 43:return "Soundproof";
 case 47:return "Thick Fat";case 49:return "Flame Body";case 50:return "Run Away";
 case 51:return "Keen Eye";case 52:return "Hyper Cutter";case 53:return "Pickup";
 case 58:return "Minus";case 61:return "Shed Skin";case 62:return "Guts";
 case 63:return "Marvel Scale";case 64:return "Liquid Ooze";case 65:return "Overgrow";
 case 66:return "Blaze";case 67:return "Torrent";case 68:return "Swarm";
 case 69:return "Rock Head";case 72:return "Vital Spirit";case 73:return "White Smoke";
 case 74:return "Pure Power";case 75:return "Shell Armor";case 79:return "Rivalry";
 case 91:return "Adaptability";case 101:return "Technician";case 104:return "Mold Breaker";
 case 110:return "Unaware";case 111:return "Tinted Lens";case 116:return "Solid Rock";
 case 117:return "Snow Warning";case 120:return "Reckless";case 125:return "Sheer Force";
 case 130:return "Cursed Body";case 131:return "Healer";case 134:return "Heavy Metal";
 case 136:return "Multiscale";case 144:return "Regenerator";case 145:return "Big Pecks";
 case 160:return "Iron Barbs";case 181:return "Tough Claws";case 204:return "Liquid Voice";
 case 1:return "Stench";
 case 4:return "Battle Armor";
 case 6:return "Damp";
 case 8:return "Sand Veil";
 case 12:return "Oblivious";
 case 16:return "Color Change";
 case 20:return "Own Tempo";
 case 21:return "Suction Cups";
 case 27:return "Effect Spore";
 case 33:return "Swift Swim";
 case 36:return "Trace";
 case 42:return "Magnet Pull";
 case 45:return "Sand Stream";
 case 46:return "Pressure";
 case 48:return "Early Bird";
 case 55:return "Hustle";
 case 56:return "Cute Charm";
 case 57:return "Plus";
 case 59:return "Forecast";
 case 60:return "Sticky Hold";
 case 80:return "Steadfast";
 case 81:return "Snow Cloak";
 case 84:return "Unburden";
 case 86:return "Simple";
 case 93:return "Hydration";
 case 102:return "Leaf Guard";
 case 107:return "Anticipation";
 case 113:return "Scrappy";
 case 115:return "Ice Body";
 case 118:return "Honey Gather";
 case 119:return "Frisk";
 case 122:return "Flower Gift";
 case 128:return "Defiant";
 case 142:return "Overcoat";
 case 143:return "Poison Touch";
 case 146:return "Sand Rush";
 case 147:return "Wonder Skin";
 case 155:return "Rattled";
 case 157:return "Sap Sipper";
 case 158:return "Prankster";
 case 165:return "Aroma Veil";
 case 166:return "Flower Veil";
 case 167:return "Cheek Pouch";
 case 171:return "Bulletproof";
 case 173:return "Strong Jaw";
 case 175:return "Sweet Veil";
 case 183:return "Gooey";
 case 195:return "Water Compaction";
 case 198:return "Stakeout";
 case 199:return "Water Bubble";
 case 217:return "Battery";
 case 218:return "Fluffy";
 case 237:return "Ball Fetch";
 case 238:return "Cotton Down";
 case 243:return "Steam Engine";
 case 245:return "Sand Spit";
 case 247:return "Ripen";
 case 258:return "Hunger Switch";
 case 269:return "Seed Sower";
 case 270:return "Thermal Exchange";
 case 273:return "Well-Baked Body";
 case 274:return "Wind Rider";
 case 277:return "Wind Power";
 case 298:return "Mycelium Might";
 default:return NULL;
 }
}
static bool protectedStat(int a,int stat){
 return a==29||a==73||(a==51&&stat==ACC)||(a==52&&stat==ATT)||(a==145&&stat==DEF);
}
static Mon*battler(int i){return paired?unit(i):i?&foe:&party.slot[0];}
static bool fireCharge[4];
static void onEntry(int side){
 fireCharge[side]=false;
 Mon*m=battler(side);
 if(m->hp){int a=ability(m);setWeather(a==45?SAND:a==117?SNOW:a==2?RAIN:a==70?SUN:FAIR);}
 if(!m->hp||ability(m)!=22)return;
 int first=paired?(side<2?2:0):!side;
 for(int k=first;k<first+(paired?2:1);k++){
  Mon*b=battler(k);
  if(b->hp&&!protectedStat(ability(b),ATT)&&ability(b)!=39&&ability(b)!=12&&ability(b)!=20)
   changes[k][ATT]=bounded(changes[k][ATT]+(ability(b)==128?1:-1));
 }
}
static void onLeave(Mon*m,int i){
 if(ability(m)==30)*condition(i)=(struct Condition){0};
 if(ability(m)==144&&m->hp)recoverHP(m,maxhp(*m)/3);
}
static int abilityPower(int a,int type,int power,bool low,bool contact){
 if(low&&((a==65&&type==13)||(a==66&&type==11)||(a==67&&type==12)||(a==68&&type==7)))return power*3/2;
 if(a==101&&power<=60)return power*3/2;
 if(a==181&&contact)return power*13/10;
 return power;
}
static void contactHit(Mon*a,int side,int defense){
 if(defense==183)changes[side][SPEED]=bounded(changes[side][SPEED]-1);
 if(defense==27&&rand()%10<3)inflict(a,side,(int[]){ASLEEP,POISONED,PARALYZED}[rand()%3],0);
 if(defense==24||defense==160)loseHP(a,atLeastOne(maxhp(*a)/8));
 int kind=defense==9?PARALYZED:defense==38?POISONED:defense==49?BURNED:0;
 if(kind&&rand()%10<3)inflict(a,side,kind,0);
}
static bool isSound(int id){
 switch(id){
 case 45:case 46:case 47:case 48:case 103:case 173:case 195:case 215:
 case 253:case 304:case 319:case 405:case 496:case 555:case 574:case 575:
 case 586:case 590:case 627:case 799:return true;
 default:return false;
 }
}
static bool jawMove(int id){
 return id==44||id==242||id==305||id==422||id==423||id==424||id==692;
}
static bool recklessMove(int id){
 switch(id){
 case 36:case 38:case 66:case 136:case 394:case 413:case 452:case 457:
 case 528:case 543:case 762:case 781:return true;
 default:return false;
 }
}
static int priorityFor(Mon*m,int id){
 return moves[id].priority+(ability(m)==158&&moves[id].cat==3);
}
static bool dampStops(int id,int attacker){
 if(id!=120&&id!=153)return false;
 if(ability(battler(attacker))==104)return false;
 for(int i=0;i<(paired?4:2);i++)
  if(battler(i)->hp&&ability(battler(i))==6)return true;
 return false;
}
static void spendPP(Mon*m,int slot,int side,int targets){
 if(slot<0)return;
 int cost=1;
 for(int i=0;i<(paired?4:2);i++){
  if(!(targets&(1<<i))||(paired?i/2==side/2:i==side))continue;
  if(battler(i)->hp&&ability(battler(i))==46)cost++;
 }
 m->pp[slot]=m->pp[slot]>cost?m->pp[slot]-cost:0;
}
static bool selfStatus(int id){
 if(healingMove(id)||forecast(id)||id==156)return true;
 for(int i=0;i<NUMSTATS;i++)if(effects[id].amount[i]>0)return true;
 return false;
}
static int lightningTarget(int user,int target,int id){
 if(moves[id].type!=14||ability(unit(user))==104||ability(unit(target))==31)return target;
 int best=-1;
 for(int i=0;i<4;i++)if(i!=user&&unit(i)->hp&&ability(unit(i))==31){
  int speed=staged(battleStat(dex[unit(i)->n].spd,unit(i)->level),changes[i][SPEED]);
  speed=combatSpeed(i,speed);
  if(speed>best){target=i;best=speed;}
 }
 return target;
}

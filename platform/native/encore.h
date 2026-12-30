// Challenge clears are per run. Hall registration and badge flags are permanent.
static void clearLeagueRun(void){
 victories[125]&=~64u;
 for(int i=310;i<=313;i++)victories[i/8]&=~(1u<<(i%8));
 victories[338/8]&=~(1u<<(338%8));
}
static void lostChallenge(void){
 if(current>=80&&current<=84)clearLeagueRun();
}
static bool returnChampion(void){
 if(current!=85||!beaten(1001)||!beaten(338))return false;
 if(!moveMap(188,6,8,1,false))return false;
 clearLeagueRun();healTeam();page=pending=talking=-1;
 notifyUser("Welcome home, Champion!");
 return true;
}
static bool leaderOffer(void){
 if(page<0||pending>=0||talking<0||people[talking].text.area!=current)return false;
 int t=duels[talking].tid;
 return t>0&&t<=320&&leaderLines[t].end&&beaten(t)&&
        page>=leaderLines[t].second&&endPage==leaderLines[t].end;
}
static bool acceptRematch(void){
 if(!leaderOffer())return false;
 page=-1;
 challenge(talking);
 return true;
}

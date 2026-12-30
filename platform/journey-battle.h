// Journey v1.0.3. Pixel-space recognition, no ROM or RAM writes.
// Output is RGB565 with 256 pixel stride. Ignore the low green bit.
struct JourneyMenu { int kind, cursor; };
static struct JourneyMenu journeyMenu;
static int journeyGoal=-1, journeyWait;
static bool journeyHeld;
static struct JourneyMenu journeyDetect(const uint16_t *p){
    struct JourneyMenu none={0,-1};
    unsigned hits[4]={0}, white[4]={0}, violet[2][4]={{0}};
    static const unsigned colors[]={0xdb08,0xf687,0x4fcf,0x7ede};
    // Early reject outside command screens.
    int edges=0;
    for(int y=113;y<159;y+=2)for(int x=110;x<240;x+=3)
        edges+=(p[y*256+x]&0xffdf)==0xffdf;
    if(edges<48)return none;
    for(int y=113;y<159;y+=2){
        int row=y>=136?2:0;
        for(int x=8;x<240;x+=2){
            unsigned c=p[y*256+x]&0xffdf;
            int a=row+(x>=175),m=row+(x>=120);
            if(x>=108 && c==(colors[a]&0xffdf))hits[a]++;
            if(c==0xffdf)white[m]++;
            if(c==(0xa19a&0xffdf)||c==(0xfb1b&0xffdf)){
                if(x>=108)violet[0][a]++;
                violet[1][m]++;
            }
        }
    }
    int commands=1;
    for(int i=0;i<4;i++)if(hits[i]<5)commands=0;
    if(!commands)for(int i=0;i<4;i++)if(white[i]<22)return none;
    unsigned *v=violet[!commands];
    int best=0;
    for(int i=1;i<4;i++)if(v[i]>v[best])best=i;
    if(v[best]<12)return none;
    for(int i=0;i<4;i++)if(i!=best&&v[i]*2>=v[best])return none;
    return (struct JourneyMenu){commands?1:2,best};
}
// Source and destination rectangles are shared by drawing and touch handling.
struct JourneyRect {int x,y,w,h,u,v,sw,sh;};
static struct JourneyRect journeyTile(int kind,int i){
    int col=i&1,row=i>>1;
    if(kind==1)return (struct JourneyRect){8+156*col,22+108*row,148,88,
        col?175:107,113+23*row,col?65:68,23};
    return (struct JourneyRect){6+156*col,10+94*row,152,87,
        col?120:7,113+23*row,113,23};
}
static const struct JourneyRect backTile={82,196,156,38,0,0,0,0};
static int journeyHit(int x,int y){
    for(int i=0;i<4;i++){
        struct JourneyRect r=journeyTile(journeyMenu.kind,i);
        if(x>=r.x&&x<r.x+r.w&&y>=r.y&&y<r.y+r.h)return i;
    }
    return -1;
}
static uint32_t journeyInput(bool held,int x,int y,bool physical){
    bool pressed=held&&!journeyHeld;
    journeyHeld=held;
    if(physical||!journeyMenu.kind){
        journeyGoal=-1;
        return 0;
    }
    if(pressed){
        journeyGoal=-1;
        if(journeyMenu.kind==2 && x>=backTile.x && x<backTile.x+backTile.w &&
           y>=backTile.y && y<backTile.y+backTile.h)return KEY_B;
        int target=journeyHit(x,y);
        if(target<0)return 0;
        if(target==journeyMenu.cursor)return KEY_A;
        journeyGoal=target;
        journeyWait=0;
    }
    if(journeyGoal<0)return 0;
    if(journeyGoal==journeyMenu.cursor||journeyWait>10){
        journeyGoal=-1;
        return 0;
    }
    // Never auto-confirm after moving. Allow two distinct D-pad pulses.
    if(journeyWait++%6)return 0;
    if((journeyGoal^journeyMenu.cursor)&1)return journeyGoal&1?KEY_RIGHT:KEY_LEFT;
    return journeyGoal&2?KEY_DOWN:KEY_UP;
}

// Coordinates here are relative to the 240x160 mirrored game area.
enum JourneyPage { OTHER_PAGE, TITLE_PAGE, RULE_PAGE, TRAINER_PAGE, QUESTION_PAGE, TALK_PAGE, START_PAGE };
struct JourneySetup {enum JourneyPage page; int row,theme;};
static struct JourneySetup setup;
static int setupTarget=-1,setupTimer;
static struct JourneySetup journeyPage(const uint16_t *pixels){
#define PIX(x,y) (pixels[(y)*256+(x)]&0xffdf)
    int theme=PIX(89,5);
    if((PIX(87,55)==0xffde&&PIX(87,95)==0x8c51&&PIX(74,55)==0x3bdd)||
       (PIX(87,95)==0xffde&&PIX(87,55)==0x8c51&&PIX(74,95)==0x3bdd))
        return (struct JourneySetup){START_PAGE,PIX(87,95)==0xffde,0};
    if(PIX(5,5)==0x661f && PIX(26,65)==0x8e9f && PIX(130,100)==0x7882)
        return (struct JourneySetup){TITLE_PAGE,0,0};
    if(PIX(11,140)==0xffdf && PIX(210,144)==0xffdf && PIX(220,144)==0x18c3)
        return (struct JourneySetup){TALK_PAGE,0,0};
    // The short Sound ribbon starts further to the right.
    if(PIX(8,86)==0x1d11 && PIX(103,7)==0x1d11)theme=0x1d11;
    if(theme==PIX(8,86) && (theme==0xe4c3||theme==0x92db||theme==0xd1c9||theme==0x1d11||theme==0x3bdd)){
        int yes=PIX(133,144),no=PIX(183,144);
        if((yes==theme&&no==0x52cd)||(no==theme&&yes==0x52cd))
            return (struct JourneySetup){QUESTION_PAGE,no==theme,theme};
        if(PIX(114,84)==theme && PIX(112,69)==0x883){
            for(int i=0;i<4;i++)if(PIX(119,36+16*i)==theme)
                return (struct JourneySetup){TRAINER_PAGE,i,theme};
            if(PIX(129,109)==theme)return (struct JourneySetup){TRAINER_PAGE,4,theme};
        }else if(PIX(12,101)==0xffde){
            for(int i=0;i<6;i++)if(PIX(26,33+16*i)==theme||PIX(26,33+16*i)==0xbdd7)
                return (struct JourneySetup){RULE_PAGE,i,theme};
        }
    }
#undef PIX
    return (struct JourneySetup){OTHER_PAGE,-1,0};
}
static bool journeyTopMenu(enum JourneyPage page){
    return page==TITLE_PAGE||page==START_PAGE||page==RULE_PAGE;
}
static uint32_t setupInput(bool fresh,int x,int y,bool physical){
    if(physical||fresh)setupTarget=-1;
    if(physical)return 0;
    if(fresh && x>=0 && x<240 && y>=0 && y<160){
        if(setup.page==START_PAGE && x>=70 && x<=170 && y>=44 && y<116){
            int row=y>=80;
            return row==setup.row?KEY_A:row?KEY_DOWN:KEY_UP;
        }
        if(setup.page==TITLE_PAGE)return KEY_START;
        if(setup.page==TALK_PAGE && y>=112)return KEY_A;
        if(setup.page==QUESTION_PAGE && y>=130 && x>=128 && x<223){
            int choice=x>=176;
            return choice==setup.row?KEY_A:(choice?KEY_RIGHT:KEY_LEFT);
        }
        bool trainer=setup.page==TRAINER_PAGE;
        if(!trainer && setup.page!=RULE_PAGE)return 0;
        if(!trainer && y<22)return x<58?KEY_L:x>=182?KEY_R:0;
        if(trainer && x<114)return 0;
        int target=trainer?(y>=98&&y<122?4:(y>=28&&y<92?(y-28)/16:-1)):
                       (y>=24&&y<120?(y-24)/16:-1);
        if(target<0)return 0;
        if(target==setup.row){
            if((trainer&&target==4)||(!trainer&&setup.theme==0xd1c9&&target==5))return KEY_A;
            return x<(trainer?196:178)?KEY_LEFT:KEY_RIGHT;
        }
        setupTarget=target;
        setupTimer=0;
    }
    if(setupTarget<0)return 0;
    if(setupTarget==setup.row||setupTimer>=30){setupTarget=-1;return 0;}
    if(setupTimer++%6)return 0;
    return setupTarget>setup.row?KEY_DOWN:KEY_UP;
}

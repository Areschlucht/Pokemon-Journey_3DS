// RGB565 touchscreen, 320 x 240. All hit regions use screen coordinates.
// Trainer preview is separate from game saves.
#ifdef __3DS__
#define TRAINER_FILE "sdmc:/3ds/JourneyAtlas/trainer.cfg"
#else
#define TRAINER_FILE "test-trainer.tmp"
#endif
static int boy,trainerError;
static void restoreTrainer(void){
    FILE *f=fopen(TRAINER_FILE,"rb");
    boy=f && fgetc(f)=='1' && fgetc(f)==EOF;
    if(f)fclose(f);
}
static void switchTrainer(void){
    boy=!boy;
    FILE *f=fopen(TRAINER_FILE,"wb");
    trainerError=!f;
    if(f){
        trainerError=fputc('0'+boy,f)==EOF;
        if(fclose(f))trainerError=1;
    }
}
enum {paper=0xffdf,red=0xe966,sky=0x551d};
static const struct MenuPalette {
    Color border,card,stitch,shadow,accent,divider,motif,textShade,row;
} themes[]={
    {0x2907,0xffbe,0xf458,0x892b,0xb20f,0xe63c,0x41ac,0xd5ba,0xe65d},
    {0x1085,0xf7bf,0x747e,0x18f0,0x2b19,0xc65d,0x194c,0xbdfb,0xd69d}
};
#define ink themes[boy].border
#define cream themes[boy].card
#define gold themes[boy].stitch
#define rust themes[boy].shadow
#define pine themes[boy].accent
#define mint themes[boy].divider
static int page,fast,showFPS=1,outline=1,pin=-1,px,py;
static void box(Color*b,int x,int y,int w,int h,Color c){
    rect(b,x+1,y,w-2,h,ink);rect(b,x,y+1,w,h-2,ink);
    rect(b,x+2,y+1,w-4,h-2,c);rect(b,x+1,y+2,w-2,h-4,c);
}
static void icon(Color*b,int x,int y,int i){
#define R(a,d,w,h,c) rect(b,x+(a),y+(d),w,h,c)
#define B(a,d,w,h,c) box(b,x+(a),y+(d),w,h,c)
    switch(i){
    case 0:
        B(1,3,16,12,gold);R(4,5,4,8,mint);R(9,5,5,4,pine);R(11,10,3,3,red);break;
    case 1:
        B(4,4,13,12,sky);B(1,1,13,12,cream);
        for(int j=3;j<=9;j+=3){R(3,j,2,2,rust);R(6,j,6,2,pine);}break;
    case 2:
        R(8,9,2,8,ink);B(3,1,12,11,red);R(6,3,4,3,paper);break;
    case 3:
        B(2,2,14,14,sky);R(8,4,2,6,paper);R(9,9,4,2,paper);break;
    case 4:
        B(2,2,14,14,rust);R(3,3,12,4,mint);R(3,7,6,8,gold);R(5,9,2,2,cream);break;
    case 5:
        B(3,3,12,12,paper);R(8,0,2,18,ink);R(0,8,18,2,ink);B(6,6,6,6,red);break;
    case 6:
        for(int j=0;j<7;j++){R(9-j,2+j,6,2,ink);R(10-j,2+j,4,1,gold);
            R(9-j,8+j,7,2,ink);R(10-j,8+j,5,1,gold);}break;
    case 7:
        for(int j=0;j<3;j++){R(3,4+j*5,13,2,ink);B(3+(j==1?7:2),2+j*5,5,6,j==1?sky:gold);}break;
    }
#undef R
#undef B
}
// Journey's stitched ribbon, also used to mark selected rows.
static void ribbon(Color*b,int x,int y,int w,int h){
    box(b,x,y,w,h,pine);
    rect(b,x+2,y+1,w-4,1,gold);
    rect(b,x+2,y+h-3,w-4,2,rust);
    for(int k=4;k<w-4;k+=4){
        rect(b,x+k,y+2,1,1,gold);
        rect(b,x+k,y+h-4,1,1,rust);
    }
}
static void caption(Color*b,int x,int y,const char*s,int selected){
    char title[48];int upper=1,i=0;
    for(;s[i]&&i<47;i++){
        unsigned char c=s[i];
        title[i]=(!upper&&c>='A'&&c<='Z')?c+32:c;
        if(i&&(unsigned char)s[i-1]==195&&i>1&&s[i-2]!=32&&c>=128&&c<=158)title[i]=c+32;
        upper=(c==' '||c=='-');
    }
    title[i]=0;
    label(b,x+1,y+1,title,selected?rust:themes[boy].textShade);
    label(b,x,y,title,selected?paper:ink);
}
static void backdrop(Color*b){
    rect(b,0,0,320,240,ink);
    for(int y=10;y<236;y+=24)for(int x=12+(y/24%2)*12;x<312;x+=24){
        for(int i=-7;i<=7;i++)for(int j=-7;j<=7;j++){
            int r=i*i+j*j;
            if((r>=36&&r<=50)||(r>4&&r<12)||(j==0&&r>9&&r<49))
                b[(x+i)*240+239-y-j]=themes[boy].motif;
        }
    }
}
static void panel(Color*b){
    const char **names=ui[lang];
    char msg[40];
    backdrop(b);
    box(b,4,4,231,194,mint);
    rect(b,6,6,227,190,cream);
    if(page){
        rect(b,37,12,164,14,rust);
        ribbon(b,48,5,142,24);
        const char *heading=names[page==1?8:page==8?13:9];
        int chars=0;
        for(const unsigned char *p=(const unsigned char*)heading;*p;p++)chars+=(*p&192)!=128;
        caption(b,119-4*chars,9,heading,1);
    }
    if(page==1){
        for(int n=0;n<49;n++){
            int x=8+n%7*32,y=32+n/7*23;
            int active=n==indexMap;
            box(b,x,y,30,22,active?pine:cream);
            snprintf(msg,sizeof msg,"%02d",n+1);
            label(b,x+7,y+4,msg,active?paper:ink);
        }
    }else if(page==8){
        for(int i=0;i<5;i++){
            int y=32+i*32;
            if(i==lang)ribbon(b,12,y,215,30);else rect(b,18,y+28,200,1,mint);
            caption(b,25,y+7,ui[i][14],i==lang);
            if(i==lang)label(b,201,y+7,"<",gold);
        }
    }else if(page==7){
        if(saveFailed||trainerError)label(b,177,10,"SD !",rust);
        static const char *camera[5][3]={
            {"ANGLE","ZOOM","SHADOWS"},{"ANGOLO","ZOOM","OMBRE"},
            {"ÁNGULO","ZOOM","SOMBRAS"},{"ANGLE","ZOOM","OMBRES"},
            {"WINKEL","ZOOM","SCHATTEN"}};
        static const char *trainer[5][3]={
            {"Trainer","Girl","Boy"},{"Allenatore","Ragazza","Ragazzo"},
            {"Entrenador","Chica","Chico"},{"Dresseur","Fille","Garçon"},
            {"Trainer","Mädchen","Junge"}};
        for(int j=0;j<8;j++){
            int y=32+j*20;
            if(j==7){
                ribbon(b,12,y,215,21);
                caption(b,19,y+2,trainer[lang][0],1);
                caption(b,146,y+2,trainer[lang][1+boy],1);
                label(b,130,y+2,"<",paper);label(b,214,y+2,">",paper);
                continue;
            }
            rect(b,18,y+19,202,1,mint);
            caption(b,19,y+3,j<4?names[10+j]:camera[lang][j-4],0);
            int v=j==3?14:j==2?15+lighting:(j==6?shadows:j?outline:showFPS)?18:19;
            snprintf(msg,sizeof msg,"%d / 3",1+(j==4?pitch:zoom));
            label(b,146,y+3,(j==4||j==5)?msg:names[v],pine);
        }
    }else{
        int l=119-mw/2,u=101-mh/2;
        for(int x=0;x<mw;x++)for(int y=0;y<mh;y++)
            b[(l+x)*240+239-u-y]=mini[x*186+y];
        int a=l+cx*mw/w,d=u+cy*mh/h;
        if(outline){
            int x=l+clamp(cx-200,0,w)*mw/w,y=u+(cy-120)*mh/h;
            int rw=l+clamp(cx+200,0,w)*mw/w-x,rh=240*mh/h;
            rect(b,x,y,rw,1,paper);rect(b,x,y+rh-1,rw,1,paper);
            rect(b,x,y,1,rh,paper);rect(b,x+rw-1,y,1,rh,paper);
        }
        if(pin==indexMap)icon(b,l+px*mw/w-9,u+py*mh/h-17,2);
        box(b,a-6,d-6,13,13,paper);
        rect(b,a-5,d-5,11,5,red);rect(b,a-5,d-1,11,2,ink);
        box(b,a-2,d-2,5,5,paper);
    }
    ribbon(b,4,201,231,35);
    caption(b,12,210,place(msg),1);
    label(b,140,210,voxel?"Voxel":"2D",paper);
    if(showFPS&&fps){snprintf(msg,sizeof msg,"%dfps",clamp(fps,0,99));label(b,190,210,msg,paper);}
    for(int i=0;i<8;i++){
        int y=3+24*i,active=(page==8&&i==7)||i==page||(i==4&&voxel)||(i==6&&fast)||(i==2&&pin==indexMap);
        if(active)ribbon(b,239,y,80,23);else box(b,242,y,77,23,themes[boy].row);
        rect(b,244,y+2,21,19,active?gold:mint);
        icon(b,245,y+2,i);
        if(i==3&&pin<0)label(b,267,y+3,names[i],0x8410);else caption(b,267,y+3,names[i],active);
    }
    for(int i=0;i<2;i++){
        int x=242+i*39;
        box(b,x,200,37,36,cream);
        for(int j=-8;j<=8;j++)rect(b,x+17+(i?1:-1)*(4-abs(j)),218+j,5,1,rust);
    }
}
static int touch(int x,int y,int press){
    int n=-1;
    if(x>=242){
        if(!press||y<3)return 1;
        if(y>=200)n=(indexMap+(x>=281?1:48))%49;
        else if(y<195){
            int i=(y-3)/24;
            if(i==1||i==7){page=page==i?0:i;return 1;}
            page=0;
            if(i==2){pin=indexMap;px=cx;py=cy;}
            if(i==3&&pin>=0){if(pin!=indexMap&&!load(pin))return 0;cx=px;cy=py;}
            if(i==4)voxel=!voxel;
            if(i==5){cx=w/2;cy=h/2;}
            if(i==6)fast=!fast;
        }
    }else if(page==1){
        if(press&&x>=8&&x<232&&y>=32&&y<193)n=(y-32)/23*7+(x-8)/32;
    }else if(page==7){
        if(press&&x>=12&&x<227&&y>=32&&y<193)switch((y-32)/20){
            case 0:showFPS=!showFPS;break;
            case 1:outline=!outline;break;
            case 2:lighting=(lighting+1)%3;break;
            case 3:page=8;break;
            case 4:pitch=(pitch+1)%3;break;
            case 5:zoom=(zoom+1)%3;break;
            case 6:shadows=!shadows;break;
            case 7:switchTrainer();break;
        }
    }else if(page==8){
        if(press&&x>=12&&x<227&&y>=32&&y<192&&(y-32)%32<30){
            chooseLanguage((y-32)/32);
            page=7;
        }
    }else if(y<198){
        cx=clamp(x-119+mw/2,0,mw)*w/mw;
        cy=clamp(y-101+mh/2,0,mh)*h/mh;
    }
    if(n>=0&&n<49){page=0;return load(n);}
    return 1;
}

// Physical focus shares the touch targets with the stylus.
static int focus=-1,clickFrames;
static void focusRect(int *x,int *y,int *width,int *depth){
    if(page==1){*x=8+focus%7*32;*y=32+focus/7*23;*width=30;*depth=22;}
    else if(page==7){*x=12;*y=32+focus*20;*width=215;*depth=20;}
    else if(page==8){*x=12;*y=32+focus*32;*width=215;*depth=30;}
    else{*x=241;*y=3+focus*24;*width=78;*depth=23;}
}
static void drawFocus(Color*b){
    if(focus<0)return;
    int x,y,r,d;
    focusRect(&x,&y,&r,&d);
    int p=clickFrames?1+(clickFrames>2):0;
    if(clickFrames)clickFrames--;
    x+=p;y+=p;r-=2*p;d-=2*p;
    for(int i=0;i<4;i++){
        int a=x+(i%2?r-6:0),c=y+(i/2?d-6:0);
        rect(b,a,c+(i/2?4:0),6,2,gold);
        rect(b,a+(i%2?4:0),c,2,6,gold);
    }
}
static int focusInput(int dx,int dy,int confirm,int back){
    int n=page==1?49:page==8?5:8;
    if(back){
        if(page==8){page=7;focus=3;}
        else{focus=page?page:-1;page=0;}
        return 1;
    }
    if(focus<0){
        if(!page&&!confirm)return 1;
        focus=page==1?indexMap:page==8?lang:0;
        if(!page)return 1;
    }
    focus=(focus+dx+dy*(page==1?7:1)+n)%n;
    if(!confirm)return 1;
    int x,y,w,h,old=page;
    focusRect(&x,&y,&w,&h);
    if(!touch(x+w/2,y+h/2,1))return 0;
    if(page!=old)focus=page==1?indexMap:page==8?lang:page==7&&old==8?3:page?0:-1;
    clickFrames=5;
    return 1;
}

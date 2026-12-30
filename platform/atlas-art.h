#include "atlas-font.h"
typedef uint16_t Color;
#define boy journeyBlue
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
static void rect(Color *b,int x,int y,int width,int depth,Color c){
    for(int i=x;i<x+width;i++)for(int j=y;j<y+depth;j++)b[j*512+i]=c;
}
static void label(Color *b,int x,int y,const char *s,Color color){
    while(*s){
        unsigned c=(unsigned char)*s++;
        if((c==194||c==195)&&*s)c=(c-194)*64+128+((unsigned char)*s++&63);
        if(c<32)c=63;
        for(int j=0;j<16;j++)for(int i=0;i<8;i++)
            if(atlasFont[c-32][j]&(128>>i))if(x+i<320)b[(y+j)*512+x+i]=color;
        x+=8;
    }
}
static void atlasBox(Color*b,int x,int y,int w,int h,Color c){
    rect(b,x+1,y,w-2,h,ink);rect(b,x,y+1,w,h-2,ink);
    rect(b,x+2,y+1,w-4,h-2,c);rect(b,x+1,y+2,w-2,h-4,c);
}
static void icon(Color*b,int x,int y,int i){
#define R(a,d,w,h,c) rect(b,x+(a),y+(d),w,h,c)
#define B(a,d,w,h,c) atlasBox(b,x+(a),y+(d),w,h,c)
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
    atlasBox(b,x,y,w,h,pine);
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
                b[(y+j)*512+x+i]=themes[boy].motif;
        }
    }
}

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#ifdef __3DS__
#include <3ds.h>
#endif
#include "font.h"
static uint16_t lit[3][4][256];
typedef uint16_t Color;
static unsigned char pixels[1600000],surface[1600000],height[1600000];
static Color palette[256],mini[224*186];
static int w,h,cx,cy,mw,mh,indexMap,voxel,fps;
#include "lang.h"
static long offsets[49]={4};
static FILE *file;
static int clamp(int x,int a,int b){return x<a?a:x>b?b:x;}
static int load(int n){
    char tag[4];
    if(!offsets[1] && (fseek(file,0,SEEK_SET)||fread(tag,1,4,file)!=4||memcmp(tag,"JAT2",4)))return 0;
    int size=0;
    unsigned char rgb[768];
    for(int i=0;i<=n;i++){
        if(i<n && offsets[i+1])continue;
        if(fseek(file,offsets[i],SEEK_SET)||fread(&w,4,1,file)!=1||fread(&h,4,1,file)!=1||
           w<320||h<240||w>3000||h>3000||w*h>1600000)return 0;
        size=w*h;
        if(i<48)offsets[i+1]=offsets[i]+776+3*size;
    }
    if(fread(rgb,1,768,file)!=768||fread(pixels,1,size,file)!=size||fread(height,1,size,file)!=size||fread(surface,1,size,file)!=size)return 0;
    for(int i=0;i<256;i++){
        unsigned char *p=rgb+3*i;
        palette[i]=(p[0]>>3)<<11|(p[1]>>2)<<5|(p[2]>>3);
        // Palette lighting avoids per-pixel color math on ARM11.
        static const int tint[3][3]={{104,102,98},{120,80,62},{49,64,100}};
        static const int gain[4]={63,82,100,115};
        for(int m=0;m<3;m++)for(int j=0;j<4;j++){
            int c[3];
            for(int q=0;q<3;q++)
                c[q]=clamp(p[q]*tint[m][q]*gain[j]/10000+(m==2?5*q:0),0,255);
            lit[m][j][i]=(c[0]>>3)<<11|(c[1]>>2)<<5|(c[2]>>3);
        }
    }
    mw=224;mh=224*h/w;
    if(mh>186){mh=186;mw=186*w/h;}
    for(int x=0;x<mw;x++)for(int y=0;y<mh;y++)
        mini[x*186+y]=palette[pixels[(y*h/mh)*w+x*w/mw]];
    indexMap=n;cx=n?w/2:528;cy=n?h/2:336;
    return 1;
}
static int pitch,zoom,shadows=1;
static void render(Color *fb){
    const int depth=voxel?1024-zoom*128:1024;
    const int tilt=voxel?760+pitch*90:1024;
    const int nearRow=voxel?184*depth/(tilt+240)+2:119;
    const int farRow=voxel?120*depth/(tilt-240)+2:120;
    // Project successive world rows from the camera toward the horizon.
    // The highest covered scanline in each column clips hidden faces.
    int edge[400];
    for(int i=0;i<400;i++)edge[i]=240;
    memset(fb,0,400*240*2);
    for(int dy=nearRow;dy>=-farRow;dy--){
        int y=cy+dy;
        if((unsigned)y>=h)continue;
        int step=voxel?depth-dy*2:1024;
        int scale=1048576/step;
        int floorY=120+(dy*tilt/step);
        int sx=cx*1024-200*step;
        for(int i=0;i<400;i++,sx+=step){
            int x=sx>>10;
            if((unsigned)x>=w)continue;
            int k=y*w+x;
            int z=voxel?(height[k]&62):0;
            if(edge[i]==240 && floorY<237)edge[i]=floorY+1;
            int top=floorY-((z*scale)>>10);
            if(top>=edge[i])continue;
            if(top<0)top=0;
            int p=voxel?surface[k]:pixels[k];
            Color color=voxel?lit[lighting][shadows?(height[k]>>6):2][p]:palette[p];
            Color *dst=fb+i*240+240-edge[i];
            if(voxel && (height[k]&1) && y>=z && z){
                // Sample down the vertical face at constant depth so window
                // frames and doors retain their proportions at every zoom.
                int v=(floorY-edge[i]+1)*step;
                for(int j=edge[i]-1;j>=top;j--,v+=step){
                    int row=clamp(v>>10,0,z-1);
                    int light=shadows && row>=z-4 ? 1:2;
                    int texel=pixels[k-row*w];
                    if(indexMap==0 && z==26 && p==254 && row<16)
                        texel=pixels[k-16*w];
                    // Viridian flower boxes stand seven pixels in front of
                    // the source facade. Read the planter, not the path.
                    if(indexMap==0 && z==8 && p==255 && y>=15){
                        texel=pixels[k-(row+7)*w];
                        light=row==7?1:2;
                    }
                    *dst++=lit[lighting][light][texel];
                }
            }else{
                for(int j=edge[i]-1;j>=top;j--)*dst++=color;
            }
            edge[i]=top;
        }
    }
}
static void rect(Color *b,int x,int y,int width,int depth,Color c){
    for(int i=x;i<x+width;i++)for(int j=y;j<y+depth;j++)b[i*240+239-j]=c;
}
static void label(Color *b,int x,int y,const char *s,Color color){
    while(*s){
        unsigned c=(unsigned char)*s++;
        if((c==194||c==195)&&*s)c=(c-194)*64+((unsigned char)*s++&63);
        if(c<32)c=63;
        for(int j=0;j<16;j++)for(int i=0;i<8;i++)
            if(font[c-32][j]&(128>>i))b[(x+i)*240+239-y-j]=color;
        x+=8;
    }
}
#include "panel.h"
#ifdef __3DS__
int main(void){
    restoreLanguage();
    restoreTrainer();
    gfxInit(GSP_RGB565_OES,GSP_RGB565_OES,false);
    file=fopen("sdmc:/3ds/JourneyAtlas/journey.bin","rb");
    int ok=file&&load(0),frames=0;
    u64 start=osGetTime();
    while(aptMainLoop()){
        hidScanInput();
        u32 down=hidKeysDown(),held=hidKeysHeld();
        if(down&KEY_START)break;
        Color *b=(Color*)gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,NULL,NULL);
        if(ok){
            touchPosition t={0};hidTouchRead(&t);
            static int dragging;
            if(down&KEY_TOUCH)dragging=page==0&&t.px<239&&t.py<198;
            static int fromTouch;
            int oldPage=page;
            if(down&KEY_TOUCH)fromTouch=1;
            else if(down)fromTouch=0;
            if(down&KEY_TOUCH)focus=-1;
            if((down&KEY_TOUCH)||(dragging&&(held&KEY_TOUCH)&&t.px<239))
                ok=touch(t.px,t.py,down&KEY_TOUCH);
            if((down&KEY_TOUCH)&&oldPage==page){
                if(page==7&&t.px>=12&&t.px<227&&t.py>=32&&t.py<192)
                    focus=(t.py-32)/20;
                if(!page&&t.px>=242&&t.py>=3&&t.py<195)
                    focus=(t.py-3)/24;
                clickFrames=5;
            }
            if(down&KEY_SELECT){page=page?0:7;focus=page?0:-1;}
            int navigating=page||focus>=0;
            if(ok && !(held&KEY_TOUCH)&&(down&(KEY_RIGHT|KEY_LEFT|KEY_UP|KEY_DOWN|KEY_A|KEY_B))&&(navigating||(down&KEY_A))){
                ok=focusInput(!!(down&KEY_RIGHT)-!!(down&KEY_LEFT),
                    !!(down&KEY_DOWN)-!!(down&KEY_UP),down&KEY_A,down&KEY_B);
            }
            if(down&KEY_Y)lighting=(lighting+1)%3;
            if(down&KEY_X)voxel=!voxel;
            if(down&(KEY_L|KEY_R))ok=load((indexMap+((down&KEY_R)?1:48))%49);
            if(!ok)continue;
            int speed=(navigating||focus>=0||page)?0:(fast||(held&KEY_B)?6:2);
            cx+=speed*(!!(held&KEY_RIGHT)-!!(held&KEY_LEFT));
            cy+=speed*(!!(held&KEY_DOWN)-!!(held&KEY_UP));
            int margin=w<400?w/2:200;
            cx=clamp(cx,margin,w-margin);cy=clamp(cy,120,h-120);
            Color *top=(Color*)gfxGetFramebuffer(GFX_TOP,GFX_LEFT,NULL,NULL);
            render(top);
            if(page){
                char msg[40];
                for(int x=0;x<400;x++){
                    int depth=30-x/32;
                    rect(top,x,0,1,depth+2,0x2104);
                    rect(top,x,0,1,depth,0);
                    rect(top,x,240-depth,1,depth,0);
                }
                caption(top,9,4,place(msg),1);
                unsigned minutes=(osGetTime()/60000)%1440;
                snprintf(msg,sizeof msg,"%02u:%02u",minutes/60,minutes%60);
                label(top,352,222,msg,paper);
            }
            panel(b);drawFocus(b);
            if(!page && fromTouch && !clickFrames)focus=-1;
            frames++;
            u64 now=osGetTime();
            if(now-start>=1000){fps=(frames*1000+500)/(now-start);frames=0;start=now;}
        }else{
            rect(b,0,0,320,240,0x0987);
            label(b,16,96,"Missing or invalid journey.bin",65535);
            label(b,16,120,"START to exit",65535);
        }
        gfxFlushBuffers();gfxSwapBuffers();gspWaitForVBlank();
    }
    if(file)fclose(file);
    gfxExit();return 0;
}
#else
int main(void){
    Color fb[400*240];
    file=fopen("journey.bin","rb");
    if(!file)return 1;
    for(int n=48;n>=0;n--){
        if(!load(n))return 2;
        if(!n){
            voxel=0;
            touch(270,180,1);
            for(int i=0;i<5;i++){
                touch(130,102,1);
                if(page!=8)return 5;
                touch(64,46+32*i,1);
                if(page!=7||lang!=i||saveFailed)return 6;
                lang=-1;restoreLanguage();if(lang!=i)return 7;
            }
            remove(LANGFILE);
            lang=1;page=8;
            FILE *f=fopen("language.ppm","wb");
            panel(fb);
            fprintf(f,"P6\n320 240\n255\n");
            for(int y=0;y<240;y++)for(int x=0;x<320;x++){
                Color c=fb[x*240+239-y];
                fputc(c>>8&248,f);fputc(c>>3&252,f);fputc(c<<3&248,f);
            }
            fclose(f);
            page=0;lang=0;
            touch(270,55,1);touch(310,220,1);touch(270,82,1);
            if(indexMap||cx!=528||cy!=336)return 3;
            touch(270,105,1);if(!voxel)return 4;
            touch(270,180,1);
            touch(100,122,1);touch(100,142,1);touch(100,162,1);
            for(int i=1;i>=0;i--){
                touch(160,182,1);
                if(trainerError||boy!=i)return 9;
                boy=!i;restoreTrainer();
                if(boy!=i)return 10;
                panel(fb);
            }
            remove(TRAINER_FILE);
            if(pitch!=1||zoom!=1||shadows)return 8;
            for(pitch=0;pitch<3;pitch++)for(zoom=0;zoom<3;zoom++)render(fb);
            pitch=zoom=0;shadows=1;
        }
        for(lang=0;lang<5;lang++)for(page=0;page<=8;page++)panel(fb);
        lang=0;
        page=0;
        for(voxel=0;voxel<=1;voxel++){
            for(lighting=0;lighting<3;lighting++){
                render(fb);
                if(voxel&&n==0){
                    char path[32];snprintf(path,sizeof path,"light%d.ppm",lighting);
                    FILE *pic=fopen(path,"wb");
                    fprintf(pic,"P6\n400 240\n255\n");
                    for(int y=0;y<240;y++)for(int x=0;x<400;x++){
                        Color c=fb[x*240+239-y];
                        fputc(c>>8&248,pic);fputc(c>>3&252,pic);fputc(c<<3&248,pic);
                    }
                    fclose(pic);
                }
            }
            lighting=0;
            render(fb);
            if(n)continue;
            FILE *out=fopen(voxel?"voxel.ppm":"flat.ppm","wb");
            fprintf(out,"P6\n400 240\n255\n");
            for(int y=0;y<240;y++)for(int x=0;x<400;x++){
                Color c=fb[x*240+239-y];
                fputc(c>>8&248,out);fputc(c>>3&252,out);fputc(c<<3&248,out);
            }
            fclose(out);
        }
    }
    page=0;focus=-1;
    focusInput(0,0,1,0);focusInput(0,1,1,0);
    if(page!=1)return 11;
    focusInput(1,0,1,0);if(indexMap!=1||page)return 12;
    page=7;focus=3;focusInput(0,0,1,0);
    if(page!=8)return 13;
    focusInput(0,0,0,1);if(page!=7||focus!=3)return 14;
    drawFocus(fb);
    return 0;
}
#endif

#include <string.h>
#include "models.h"
static bool cottagesEnabled;
struct CottageHit { int x,y,kind,votes; };
static int drawCottages(uint16_t *p){
    static struct CottageHit hits[1024];
    static uint16_t buckets[2048];
    memset(buckets,0,sizeof buckets);
    int count=0,drawn=0;
    for(int y=0;y<159;y++){
        const uint16_t *r=p+y*256;
        unsigned key=0;
        for(int x=1;x<240;x++){
            key=(key>>1)|((r[x]!=r[x-1])<<14);
            int i=heads[key];
            if(!i||x<15)continue;
            unsigned v=0;
            for(int j=0;j<16;j++)v|=(r[x-15+j]!=r[x-15+j+256])<<j;
            for(;i;i=anchors[i].next){
                const struct Anchor *a=anchors+i;
                if(v!=a->v)continue;
                int left=x-15-a->x,top=y-a->y,k=0;
                unsigned hash=((unsigned)left*2357u+(unsigned)top*593u+a->n*103u)&2047;
                for(int probe=0;probe<8;probe++,hash=(hash+1)&2047){
                    if(!buckets[hash]){
                        if(count<1024){
                            hits[count]=(struct CottageHit){left,top,a->n,1};
                            buckets[hash]=++count;
                        }
                        break;
                    }
                    k=buckets[hash]-1;
                    if(hits[k].x==left&&hits[k].y==top&&hits[k].kind==a->n){hits[k].votes++;break;}
                }
            }
        }
    }
    for(int pass=0;pass<6;pass++){
        int best=-1;
        for(int i=0;i<count;i++)if(hits[i].votes>=3&&(best<0||hits[i].votes>hits[best].votes))best=i;
        if(best<0)break;
        struct CottageHit h=hits[best];hits[best].votes=0;
        int n=h.kind,w=n==2?176:n==1?64:80,rows=n==2?128:n==3?64:72;
        const uint8_t *src=n==3?src3:n==2?src2:n?src1:src0;
        const uint16_t *view=n==3?mesh3:n==2?mesh2:n?mesh1:mesh0;
        if(n==2&&h.votes<95)continue;
        if(n!=2){
            int yaw=(h.x+w/2-120)/21;
            if(yaw>4)yaw=4;
            if(yaw<-4)yaw=-4;
            view+=(4+yaw)*w*rows;
        }
        int x0=h.x<0?-h.x:0,x1=h.x+w>240?240-h.x:w;
        int y0=h.y<0?-h.y:0,y1=h.y+rows>160?160-h.y:rows;
        if(n!=2&&y0<8)y0=8;
        // Vote on each source color to track palette changes. Foreground
        // pixels that don't belong to the background pass through unchanged.
        uint16_t palette[256]={0},balance[256]={0};
        int total=0,match=0;
        for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
            int c=src[y*w+x];uint16_t rgb=p[(h.y+y)*256+h.x+x];
            if(!balance[c])palette[c]=rgb;
            balance[c]+=palette[c]==rgb?1:-1;total++;
        }
        for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++)
            match+=p[(h.y+y)*256+h.x+x]==palette[src[y*w+x]];
        if(total<(n==2?5000:300)||match*100<total*(n==2?78:80))continue;
        if(n!=2&&palette[189]==palette[190]&&y0<40&&y1>25)continue;
        for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
            int k=y*w+x;
            uint16_t *d=p+(h.y+y)*256+h.x+x;
            if(view[k]&&*d==palette[src[k]])*d=view[k];
        }
        for(int i=0;i<count;i++)if(abs(hits[i].x-h.x)<w/2&&abs(hits[i].y-h.y)<rows/2)hits[i].votes=0;
        drawn++;if(n==2)break;
    }
    return drawn;
}

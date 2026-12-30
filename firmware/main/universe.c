#include "app.h"
#include <math.h>
#include <stdbool.h>
#include <string.h>
typedef struct { int8_t x,y; uint16_t color; } Dot;
typedef struct { float x,y,z; unsigned links,n; Dot dots[160]; } Body;
static const Body bodies[]={
#include "assets.inc"
};
typedef struct {float x,y,s;} Point;
static float ca,sa,cb,sb;
static bool orbits=true,links=true;
static int birth=-1;
static uint16_t *buf;
static Point project(float x,float y,float z){
    float a=x*ca-z*sa,b=z*ca+x*sa;
    float s=3.f/(3.f-b*cb-y*sb);
    return (Point){117.6f+a*100.8f*s,110.4f+(y*cb-b*sb)*100.8f*s,s};
}
static void put(int x,int y,uint16_t color){
    if((unsigned)x<240 && (unsigned)y<240)buf[y*240+x]=__builtin_bswap16(color);
}
static float dash(Point a,Point b,float start,int period,int on,uint16_t color){
    float dx=b.x-a.x,dy=b.y-a.y,d=sqrtf(dx*dx+dy*dy);
    for(int i=(int)ceilf(start);i<start+d;i++)if(i%period<on){
        float t=(i-start)/d;
        put(lroundf(a.x+t*dx),lroundf(a.y+t*dy),color);
    }
    return start+d;
}
static void orbit(int i,Point first){
    float x=bodies[i].x,y=bodies[i].y,z=bodies[i].z,t=i==2?.52f:-.49f;
    float a=-z-y*t,b=x*t,f=sqrtf((x*x+y*y+z*z)/(a*a+b*b+x*x)),len=0;
    for(int j=1;j<=180;j++){
        float k=cosf(.034906585f*j),l=sinf(.034906585f*j)*f;
        Point end=project(x*k+a*l,y*k+b*l,z*k+x*l);
        len=dash(first,end,len,8,4,0xbd14);
        first=end;
    }
}
static void render(uint16_t *frame,uint32_t ms){
    buf=frame;
    memset(buf,0,240*240*2);
    float a=ms*.00012f,b=.28f*sinf(ms*.00016f);
    ca=cosf(a);sa=sinf(a);cb=cosf(b);sb=sinf(b);
    Point p[12];
    for(int i=0;i<12;i++)p[i]=project(bodies[i].x,bodies[i].y,bodies[i].z);
    if(orbits){orbit(2,p[2]);orbit(6,p[6]);}
    if(links)for(int i=0;i<12;i++)for(int j=0;j<i;j++)
        if(bodies[i].links&(1u<<j))dash(p[i],p[j],0,5,2,0x7db7);
    if(birth==-2)birth=ms;
    float flash=birth<0?0:fmaxf(0,1-(ms-(unsigned)birth)/1300.f);
    for(int i=0;i<12;i++){
        float r=(i?1.7f+i%3*.42f:4)*sqrtf(p[i].s)*(1+.07f*sinf(ms*.0017f+i));
        int s=(int)fmaxf(1,roundf(r*.5f*(1+(i==11?flash:0))));
        int x=lroundf(p[i].x),y=lroundf(p[i].y);
        for(unsigned j=0;j<bodies[i].n;j++){
            Dot d=bodies[i].dots[j];
            for(int u=0;u<s;u++)for(int v=0;v<s;v++)put(x+d.x*s+u,y+d.y*s+v,d.color);
        }
        if((ms/360+i)%9==0)for(int k=-1;k<=1;k++){
            put(x+5*s+k,y-6*s,0xffff);put(x+5*s,y-6*s+k,0xffff);
        }
    }
    buf=NULL;
}
static void enter(void){birth=-1;}
static void key(int c){
    if(c=='o')orbits=!orbits;
    if(c=='l')links=!links;
    if(c=='b')birth=-2;
}
static void leave(void){buf=NULL;}
const CubeApp universe={"AmberUniverse",enter,render,key,leave};

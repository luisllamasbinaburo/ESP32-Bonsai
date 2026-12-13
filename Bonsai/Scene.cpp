// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
namespace world {
constexpr uint32_t duration=config::GrowthMs;
static_assert(duration>0,"Use a positive growing time");
bool Scene::begin(int w,int h) {
    if(!init(w,h)) return false;
    replant(); draw();
    return true;
}
void Scene::replant() { age_=time_=0; paused_=false; season_=0; }
void Scene::update(uint32_t dt) {
    if(paused_) { draw(); return; }
    age_=dt>=duration-age_?duration:age_+dt;
    time_=(time_+dt%120000)%120000;
    draw();
}
void Scene::backdrop() {
    // Paper screen and a circular opening framing distant hills.
    Color paper=rgb(231,208,167),wood=rgb(80,48,38);
    box(0,0,W,H,paper);
    for(int x=2;x<W;x+=19) {
        box(x,0,2,114,rgb(184,143,107));
        box(x+2,0,1,114,rgb(249,231,201));
    }
    for(int y=13;y<114;y+=25) box(0,y,W,2,rgb(185,147,111));
    for(int x:{4,229}) {
        box(x,0,7,114,wood);
        box(x+2,0,2,114,rgb(130,77,50));
    }
    const Color sky[]={rgb(255,215,203),rgb(155,205,202),rgb(255,183,120),rgb(167,193,222)};
    oval(120,58,98,96,wood);
    for(int x=27;x<=213;x++) {
        int dx=x-120;
        int span=int(sqrtf(float(93*93-dx*dx)));
        int h1=55+int(9*sinf(x*.071f)+4*cosf(x*.145f));
        int h2=77+int(6*cosf(x*.073f)-5*sinf(x*.12f));
        for(int y=limit(58-span,0,114);y<=58+span && y<114;y++) {
            Color c=mix(sky[season_],rgb(255,246,209),y*4);
            if((x-62)*(x-62)+(y-32)*(y-32)<225) c=rgb(255,249,210);
            if(y>=h1) c=mix(rgb(144,169,159),c,110+limit((y-h1)*7,0,130));
            if(y>=h2) c=mix(rgb(84,127,129),c,80+limit((y-h2)*6,0,150));
            dot(x,y,c);
        }
    }
    box(0,111,W,24,wood);
    for(int j=114;j<H;j++) {
        box(0,j,W,1,rgb(142-(j-114)*2,79-(j-114),49));
        for(int i=0;i<5;i++) box(hash(51*j+i)%W,j,12+hash(i+j)%36,1,rgb(122,66,46));
    }
    oval(124,125,62,5,rgb(64,39,34));
}
void Scene::pot() {
    Color dark=rgb(15,48,60),glaze=rgb(30,104,121);
    for(int x:{91,139}) box(x,119,10,6,dark);
    for(int j=0;j<15;j++) {
        int w=39-j/2;
        box(120-w,106+j,2*w,1,mix(glaze,dark,j*14));
        box(124+w/2,106+j,w/3,1,mix(glaze,dark,155));
        box(126-w,106+j,3,1,mix(glaze,65535,45));
    }
    box(77,102,86,6,dark);
    box(78,103,84,3,rgb(53,140,146));
    box(79,103,80,1,rgb(117,182,170));
    box(86,118,68,1,rgb(183,139,71));
    for(int x:{88,149}) box(x,109,2,8,rgb(187,151,80));
    for(int i=-1;i<=1;i++) {
        line(115+i*7,115,119+i*7,111,rgb(189,153,87));
        line(119+i*7,111,123+i*7,115,rgb(189,153,87));
    }
}
// Grow each branch along its own quadratic curve and taper the new wood.
void Scene::branch(int x,int y,int u,int v,int a,int b,float r,float end,float progress) {
    if(progress<=0) return;
    int steps=abs(x-u)+abs(y-v)+abs(a-u)+abs(b-v)+1;
    for(int i=0;i<=steps;i++) {
        float t=progress*i/steps,s=1-t;
        int cx=int(x*s*s+2*u*s*t+a*t*t+.5f),cy=int(y*s*s+2*v*s*t+b*t*t+.5f);
        int size=int((r*s+end*t)*bound(1.6f-i/float(steps)+progress*.4f,.3f,1));
        oval(cx,cy,size,size,rgb(61,38,33));
        if(size>1) {
            oval(cx-1,cy-1,size-1,size-1,rgb(108,65,41));
            dot(cx-size+1,cy-1,rgb(171,113,66));
            if(size>3) dot(cx-2,cy,rgb(75,47,37));
        }
    }
}
void Scene::leaves(int x,int y,int radius,float p,int seed) {
    if(p<=0) return;
    const Color dark[]={rgb(77,85,56),rgb(18,70,53),rgb(129,43,20),rgb(106,122,127)};
    const Color mid[]={rgb(202,100,122),rgb(55,130,65),rgb(218,69,20),rgb(199,216,218)};
    const Color sun[]={rgb(255,221,210),rgb(154,200,76),rgb(255,183,41),rgb(255,252,239)};
    int r=int(radius*p);
    float wave=sinf(.0017f*time_+seed);
    int sway=int(1.3f*wave);
    // Stagger the emergence of leaf clusters. Sunlit tips face left.
    for(int i=0;i<55;i++) {
        uint32_t h=hash(seed*977+i);
        float u=float(int(h%201)-100)*.01f;
        int a=x+int(u*r)+sway;
        int b=y+2-int((1-u*u)*r*.31f)+int((h>>9)%7)-3;
        int w=1+int(p*(2+(h>>16)%5)),v=1+int(p*(1+(h>>21)%4));
        if(season_==3) { if(i%3) continue; v=1; w=2; }
        Color c=mix(mid[season_],sun[season_],int((h>>12)%110));
        oval(a,b,w,v,dark[season_]);
        oval(a-1,b-2,w-1,v-1,c);
        dot(a-2,b-v-1,sun[season_]);
        if(season_==0 && i%4==0) oval(a,b-2,2,1,sun[season_]);
    }
}
void Scene::draw() {
    backdrop();
    float age=float(age_)/duration;
    auto grow=[age](float start,float length) {
        float k=bound((age-start)/length,0,1);
        return k*k*(3-2*k);
    };
    float thickness=.15f+.85f*sqrtf(age);
    oval(120,102,41,5,rgb(70,50,33));
    for(int i=0;i<85;i++) {
        int x=int(hash(i)%73)-36;
        int y=99+x*x/370-int(hash(11+i)%4);
        oval(120+x,y,3,2,i%3?rgb(84,111,44):rgb(132,149,56));
    }
    // Roots, then a continuous S-shaped trunk. Each joint starts at the
    // preceding tip, so the crown stays attached during the entire growth.
    for(int i=-2;i<=2;i++)
        branch(115,98,115+6*i,96,117+13*i,102,5*thickness,0,grow(.03f,.57f));
    branch(115,101,87,82,112,73,9*thickness,6*thickness,.32f+.68f*grow(0,.22f));
    branch(112,73,144,61,125,52,6*thickness,4*thickness,grow(.22f,.19f));
    branch(125,52,104,41,128,34,4*thickness,3*thickness,grow(.41f,.15f));
    branch(128,34,150,26,129,20,3*thickness,1,grow(.56f,.15f));
    struct Limb { int x,y,u,v,a,b,r; float start; };
    static const Limb limbs[]={
        {105,79,80,82,62,73,23,.20f},{107,77,88,68,83,60,15,.26f},
        {128,62,157,73,179,60,22,.35f},{128,60,153,60,160,50,16,.39f},
        {118,46,99,51,78,42,19,.49f},{117,43,97,35,102,30,13,.52f},
        {132,33,151,43,169,35,15,.59f},{136,26,146,26,152,20,12,.69f},
        {129,20,117,20,120,17,18,.71f}
    };
    int id=0;
    for(auto l:limbs) {
        float p=grow(l.start,.15f);
        branch(l.x,l.y,l.u,l.v,l.a,l.b,3.8f*thickness*p,1,p);
        for(int s:{-1,1}) {
            float q=grow(l.start+.15f,.09f);
            branch(l.a,l.b,l.a+7*s,l.b+1,l.a+s*l.r*2/3,l.b-5,1.6f*q,0,q);
            branch(l.a,l.b,l.a+2*s,l.b-5,l.a+6*s,l.b-9,1,0,q);
        }
        leaves(l.a,l.b-2,l.r,grow(l.start+.15f,.14f),id++);
    }
    // Fine ridges follow the exposed lower trunk as the bark thickens.
    if(age>.28f) {
        for(int i=0;i<3;i++) {
            for(int j=0;j<21;j++) {
                float t=.09f+j*.043f,s=1-t;
                int x=int(115*s*s+174*s*t+112*t*t+(i-1)*thickness*3);
                int y=int(101*s*s+164*s*t+73*t*t);
                dot(x,y,i==1?rgb(84,46,30):rgb(141,88,49));
            }
        }
    }
    // A pair of seed leaves follows the first shoot.
    if(age<.36f) {
        float t=.32f+.68f*grow(0,.22f),s=1-t;
        int x=int(115*s*s+174*s*t+112*t*t),y=int(101*s*s+164*s*t+73*t*t);
        for(int side:{-1,1}) {
            int r=int((1-grow(.24f,.12f))*5);
            oval(x+r*side,y-2,r,r/2,rgb(60,125,57));
            line(x,y,x+side*r*2,y-3,rgb(156,189,72));
        }
    }
    pot();
}
}

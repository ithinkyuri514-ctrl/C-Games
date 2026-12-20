// Names in the Veil have no feet, a broken outline and a trailing stitch.
// Material clues are things one can physically pick up, never tinted NPCs.
#include "render_echoes.inc"
void faded(Renderer&r,int x,int y,int id,float t,int s=1){
    using C=uint32_t;
    if(id==27){imprint(r,x,y,s,false,t);return;}
    constexpr int mask[]={
        10,4,14,15,2,5,18,19,8,3,9,0,
        0,13,2,3,4,5,6,9,8,15,10,11,
        0,1,14,17,3,8,4,6,10,9,14,5,
        13,12,11
    };
    int j=std::clamp(id,0,int(std::size(mask))-1);
    C edge=(j%3==1?0xa8d2ff:j%3==2?0xbbefbb:0x8bf4db);
    C ink=0x141934,blue=mix(edge,ink,.62f);
    Figure a{r,x,y,s,1};
    int lift=3+int(1.9f*std::sin(t*2.2f+.5f*j));
    r.glow(x,y-s*22,37*s,edge,.13f);
    for(int i=0;i<9;i++){
        int k=(i*7+int(t*11))%37;
        int d=(i%2?1:-1)*(8+int(5*std::sin(i+t*2+k*.21f)));
        a.pin(d,k+1,mix(edge,ink,(i%4)*.19f));
    }
    for(int i=0;i<4;i++)a.thread(-7+i*4,2,-5+i*4,lift+5,blue);
    Figure ghost{r,x,y-lift*s,s,1};
    static Renderer glyph(56,54);
    std::fill(glyph.pixels.begin(),glyph.pixels.end(),0u);
    Figure image{glyph,27,52,1,1};
    image.person(mask[j],t,true,j==1||j==3||j==6||j==7);
    for(int v=0;v<49;v++)for(int u=-23;u<=23;u++){
        int cell=(51-v)*56+u+27;
        C c=glyph.pixels[cell];if((c>>24)<185u)continue;
        int lum=(((c>>16)&255)*2+((c>>8)&255)*3+(c&255))/6;
        if(v<9&&int(hash(u+37,v+19)%9)>=v)continue;
        C shade=lum<105?mix(ink,blue,lum/104.f):mix(blue,edge,(lum-105)/100.f);
        if(lum>201)shade=mix(edge,White,.55f);
        if((glyph.pixels[cell-1]>>24)<185u||(glyph.pixels[cell-56]>>24)<185u)
            shade=mix(shade,edge,.43f+.24f*std::sin(t*3+.17f*v));
        ghost.pin(u,v,shade);
    }
    if(j>=12)tradeMark(ghost,j,t,edge,blue);
    if(j==0){
        ghost.thread(7,14,13,26,edge);ghost.thread(6,14,11,11,0xeb786d);
        for(int q=-8;q<9;q++)ghost.pin(q,7+int(2*std::sin(t*2+q*.3f)),0xef8f7b);
    }
    if(j==1){
        ghost.thread(-8,1,-10,27,0x69729c);
        ghost.thread(-10,27,-10,36,edge);
        ghost.thread(-10,35,-7,30,edge);ghost.thread(-10,35,-13,30,edge);
        ghost.bead(7,13,2,2,Gold);
    }
    if(j==2){ghost.thread(7,16,14,9,edge);ghost.bead(9,14,2,2,Gold);ghost.pin(14,10,Gold);}
    if(j==4){
        for(int d:{-1,1}){
            ghost.thread(d*3,30,d*8,39,blue);
            ghost.bead(d*9,36,3,1,edge);ghost.bead(d*6,39,2,1,0x82bf90);
        }
    }
    if(j==5){
        ghost.thread(-10,8,-9,29,0x939dbe);ghost.patch(-13,25,9,5,blue);ghost.patch(-13,29,8,1,edge);
    }
    if(j==7)for(int k=0;k<6;k++)ghost.patch(-6,15-k*2,12-k,1,k%2?blue:edge);
    for(int q=-10;q<=10;q++){
        int v=int(2.2f*std::sin(t*2+q*.39f));
        if((q+11)%3)a.pin(q,v+lift+1,edge);
        if((q+12)%4==0)a.pin(q,v+lift+4,blue);
    }
}
void anchorProp(Renderer&r,int x,int y,int id,int scale,float t){
    Figure a{r,x,y,scale,1};
    constexpr uint32_t dark=0x23192a,wood=0x714034,trim=0xad7854;
    if(id==3){
        a.patch(-12,0,25,4,dark);a.patch(-10,4,21,2,trim);
        for(int k=0;k<3;k++)a.bead(0,21,11-k,18-k,k==0?dark:k==1?Gold:0x293749);
        for(int j=-6;j<=6;j++){
            a.thread(j,13-j/2,j+2,22-j/2,j%5?0x4d6c7a:0x8e9e91);
            if(j<3)a.patch(j-4,25+j/3,1,9,0x7c4251);
        }
        a.thread(-10,33,-3,39,0xe49b78);a.jewel(0,21,0xadcddf);
    }else if(id==6){
        for(int i=-2;i<=2;i++){
            a.patch(i*4-1,0,5,5,dark);a.patch(i*4-1,3,4,2,trim);
        }
        a.patch(-5,4,10,20,dark);a.patch(-4,5,8,18,wood);a.patch(-2,6,2,16,trim);
        a.bead(0,23,6,2,trim);
        for(int k=0;k<3;k++)a.thread(-5,19-k*2,6,17-k*2,0xdeac72);
        a.thread(4,17,12,4,0xdeac72);a.bead(11,3,4,1,trim);
        a.thread(0,21,14,18,trim);a.patch(11,9,6,9,dark);a.patch(12,10,4,6,Gold);
        r.glow(x+14*scale,y-13*scale,13*scale,Gold,.41f);
    }else if(id==7){
        a.patch(-12,0,25,3,dark);a.patch(-10,3,21,31,0x47414b);a.bead(0,33,10,5,0x605663);
        for(int d:{-1,1})a.patch(9*d,4,1,30,0xada183);
        for(int k=0;k<8;k++)a.patch(-6,7+k*3,9+(k*7)%5,1,0x9f9478);
        a.thread(-6,14,7,23,0x312938);a.thread(-3,24,1,29,dark);a.jewel(0,33,Gold);
    }else{
        for(int d:{-1,1})a.patch(7*d,0,2,14,wood);
        a.patch(-9,13,19,3,trim);a.patch(-8,17,15,2,wood);a.patch(-8,19,13,2,0xc4a677);
        a.thread(-3,16,7,21,Gold);a.bead(-5,22,4,2,0xaf614a);
    }
    for(int n=0;n<6;n++)a.pin((n*13)%19-9,3+(7*n+int(t*8))%30,n%2?Gold:trim);
}
void absentChair(Renderer&r,int x,int y,float t){
    Figure a{r,x,y,1,1};
    a.patch(-9,0,3,33,0x49374d);a.patch(-8,0,1,33,0x8f787f);
    a.patch(5,0,3,14,0x57394c);a.patch(-8,11,17,3,0x825261);
    a.patch(-6,14,12,4,0x8e89ac);a.patch(-5,16,11,2,0xf5d1a1);
    a.thread(4,16,11,25,Teal);a.bead(11,25,2,3,0x90ccae);
    int z=24+int(2*std::sin(t*2));
    a.jewel(1,z,Teal);r.glow(x,y-z,20,Teal,.23f);
}

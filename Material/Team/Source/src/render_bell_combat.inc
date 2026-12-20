struct Forewarning {
    using C=uint32_t;
    Renderer& r;const Game& g;const Enemy& e;int x,y;
    C plane(bool shade)const{return shade?0x6affed:0xffb05c;}
    void lane(int a,int b,int u,int v,bool shade){
        int dx=u-a,dy=v-b;
        int n=std::max(1,int(std::hypot(float(dx),float(dy))/6));
        bool other=shade!=g.spirit;
        C c=plane(shade);if(other)c=mix(c,Ink,.45f);
        for(int j=0;j<n;j+=other?2:1){
            int px=a+dx*j/n,py=b+dy*j/n;
            r.rect(px-1,py-1,4,4,Ink);r.rect(px,py,2,2,c);
        }
        int m=shade?5:4;
        diamond(r,u,v,m+1,Ink);
        if(shade)diamond(r,u,v,m,c);
        else r.rect(u-3,v-3,7,7,c);
        if(other)diamond(r,u,v,m-1,Ink);else r.pixel(u,v,White);
    }
    void glyph(int u,int v,int kind,C c){
        auto ln=[&](int a,int b,int x,int y){r.line(u+a,v+b,u+x,v+y,c);};
        switch(kind){
        case 0:ln(-6,6,5,-5);ln(-4,1,-1,4);ln(-3,5,5,-4);break;
        case 1:diamond(r,u,v,6,c);diamond(r,u,v,4,Ink);diamond(r,u,v,2,c);break;
        case 2:for(int i:{-5,0})for(int d:{-1,1})ln(i,5*d,i+5,0);break;
        default:ln(-4,-6,0,0);ln(-4,6,0,0);ln(-5,0,6,0);ln(3,-2,6,0);ln(3,2,6,0);break;
        }
    }
    void preview(){
        int u=int(e.aimX-g.cameraX),v=int(e.aimY-g.cameraY);
        int f=e.facing;bool z=e.stampSpirit;
        C c=plane(z);
        if(bell::isCopy(e)){
            int k=e.imprint.move;
            if(e.kind==24&&city::brake::fitted(g)&&g.save.bell.teeth==3){
                r.circle(x,y-97,14,Ink);glyph(x,y-97,k,Muted);
                r.line(x-9,y-106,x+9,y-88,Teal);
                r.line(x-9,y-105,x+8,y-88,Teal);
                return;
            }
            if(k==0)lane(x,y-15,x+f*(e.imprint.flavor==5?130:e.imprint.flavor==1?102:77),y-15,z);
            else if(k==2)lane(x,y-8,x+f*160,y-8,z);
            else{
                float a=std::atan2(float(v-y+10),float(u-x));
                for(int i=-1;i<=1;i++){
                    if(k==3&&i)continue;
                    lane(x,y-23,x+int(std::cos(a+.21f*i)*205),y-23+int(std::sin(a+.21f*i)*205),z);
                }
            }
            int a=x,b=y-98;
            r.circle(a,b,14,Ink);r.circle(a,b,11,c);r.circle(a,b,9,Ink);
            glyph(a,b,k,c);
            bool hit=bell::copyWindow(g,e)>0;
            if(hit){r.rect(a+15,b-7,12,14,Ink);r.text(a+18,b-3,"Q",g.spirit!=z?Teal:Gold);}
        }else if(e.kind==10&&e.attackPattern==4){
            int n=g.save.bell.fixed(bell::Winch)?1:2;
            for(int j=0;j<n;j++){
                int a=u-j*f*88;
                for(int d:{-1,1})lane(a+d*26,v-165,a+d*26,v-5,z);
                r.blend(a-25,v-164,51,158,0xef6941,.21f-j*.1f);
                r.rect(a-25,v-4,50,3,Ink);r.rect(a-24,v-3,48,1,0xff8976);
                for(int i=0;i<=j;i++)diamond(r,a-4*j+8*i,v-42,3,Gold);
            }
        }else if(e.kind==10){
            for(int i=0;i<19;i++){
                float t=i/18.f;
                int a=x+int(f*(t<.34f?t*195:67-(t-.34f)*300)),b=y-25-int(std::max(0.f,144*t*(1-1.4f*t)));
                diamond(r,a,b,3,Ink);diamond(r,a,b,2,c);
            }
        }else if(e.kind==11&&e.attackPattern==4){
            for(int j=0;j<(g.save.bell.fixed(bell::Choir)?2:3);j++)
                for(int d:{-1,1}){
                    int h=v-(d<0?13:49)-11*j;
                    lane(u+166*d,h,u-76*d,h,d>0);
                }
        }else if(e.kind==11){
            for(int i=-1;i<=1;i++)for(int j=0;j<2;j++){
                int a=u+i*92+44*j;lane(a,v-150,a,v-9,z!=(j>0));
            }
        }else if(e.kind==12){
            for(int i=0;i<(g.save.bell.fixed(bell::Boiler)?2:3);i++)for(int j=-1;j<=1;j++){
                int a=u+(i-1)*85;lane(a,v-13,a+j*27,v-107,z!=(i==1));
            }
        }
    }
    void weight(){
        if(e.phase!=2||e.kind!=10||e.attackPattern!=4)return;
        int j=e.actionTime>.59f;
        if(j&&g.save.bell.fixed(bell::Winch))return;
        int a=int(e.aimX-g.cameraX)-j*e.facing*88;
        float phase=e.actionTime-(j?.85f:.18f);
        int b=int(e.aimY-g.cameraY)-int(std::min(1.f,std::abs(phase)*(phase<0?5.55f:2.65f))*184);
        for(int v=int(e.aimY-g.cameraY)-298;v<b-23;v+=8){
            int w=v%16?3:2;
            r.rect(a-w,v,w*2,8,Ink);r.rect(a-w+1,v+1,w+1,6,0x9c8269);
        }
        for(int i=0;i<26;i++){
            int w=std::min(25,33-i);r.rect(a-w,b-i,2*w,1,i%9==0?Gold:i<3?0xe57247:0x3c2b35);
        }
        diamond(r,a,b-11,7,Gold);diamond(r,a,b-11,5,Ink);diamond(r,a,b-11,2,Teal);
    }
};
void bolt(Renderer& r,const Projectile& shot,int x,int y,bool spirit){
    uint32_t c=shot.plane==2?0x70f3ef:0xffac62;
    if(!shot.activeIn(spirit)){
        for(int d:{-1,1}){
            r.rect(x+d*4,y-1,1,3,mix(c,Ink,.5f));r.rect(x-1,y+d*4,3,1,mix(c,Ink,.5f));
        }
        return;
    }
    int m=std::max(3,int(shot.radius));
    r.glow(x,y,19,c,.34f);
    for(int k=1;k<4;k++)r.circle(x-int(shot.vx*.026f*k),y-int(shot.vy*.026f*k),m-k,mix(c,Ink,.2f*k));
    r.circle(x,y,m+2,Ink);
    if(shot.plane==2)diamond(r,x,y,m+1,c);else r.rect(x-m+1,y-m+1,m*2-1,m*2-1,c);
    r.circle(x,y,m/2,White);
}

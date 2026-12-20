// Each silhouette can be recognised before it winds up. The small samples in
// the field guide share the same joints, colours and timing with the live foe.
void wildSprite(Renderer&r,int x,int y,const Enemy&e,float t,int zoom=1,bool veil=false){
    using namespace wild;
    using C=uint32_t;
    static constexpr C palette[]={0xcf5880,0xd9a765,0xa6b95b,0xadabd9,0xdb6963,0xffa44e,0x7acbcb,0xe0c0d0,0xd7d9ba,0x90d2ed,0xffca65,0xbfa3e4,0xe68741,0x94cbea,0xdbaf73,0xbd9bf2};
    static_assert(std::size(palette)==species);
    int k=e.breed;
    C coal=0x100d19,c=palette[k],bright=e.hitFlash>0?White:veil?mix(c,0x99eeee,.39f):c;
    C mid=mix(bright,0x1a1524,.43f),low=mix(mid,0x10112b,.62f);
    C shine=mix(bright,White,.52f),eye=veil?0x88ffff:0xff8754;
    int breath=int(std::sin(t*4+e.id)*1.4f),step=int(std::sin(t*10+e.id)*2.4f);
    bool coil=e.phase==1,firing=e.phase==2;
    int lean=coil?-2:firing?3:0;
    Figure a{r,x,y,zoom,e.facing};
    auto thorn=[&](int u,int v,int m,int n,C color){
        a.thread(u-1,v,m,n,coal);a.thread(u+1,v,m,n,low);
        a.thread(u,v,m,n,color);a.pin(m,n,shine);
    };
    auto leg=[&](int u,int v,int j,int h,int end,int w){
        for(int m=-1;m<=1;m++){
            a.thread(u,v+m,j+m,h,m==1?mid:low);
            a.thread(j+m,h,end+m,w,m==-1?bright:coal);
        }
        a.pin(end,w,shine);
    };
#include "render_gallery_foes.inc"
    }else if(k==Leech){
        for(int i=11;i>=0;i--){
            int v=i*2+3,u=-3+int(5*std::sin(.32f*i+t*2.5f))+lean*i/8;
            a.bead(u,v,6,4,coal);a.bead(u,v,5,3,i%3?low:mid);
            a.thread(u-3,v+1,u,v+2,bright);
            if(i%2==0)a.pin(u+3,v+1,eye);
        }
        int u=4+lean;
        a.bead(u,21,7,7,mid);a.bead(u+2,21,6,6,bright);a.bead(u+3,21,5,5,coal);
        for(int j=0;j<9;j++){
            float d=.69813f*j+t;
            a.pin(u+3+int(4*std::cos(d)),21+int(4*std::sin(d)),shine);
        }
        if(coil)a.bead(u+3,21,2,2,eye);
        for(int d:{1,-1})thorn(-3,5,-6+d*7,0,bright);
    }else if(k==Shell){
        if(firing){
            a.bead(0,10,11,11,coal);a.bead(0,10,10,10,mid);
            for(int j=0;j<6;j++){
                float z=t*10+j*1.0472f;
                thorn(0,10,int(11*std::cos(z)),10+int(11*std::sin(z)),bright);
            }
            a.bead(0,10,4,4,coal);a.bead(0,10,2,2,Teal);return;
        }
        int h=e.phase==3?4:7;
        for(int d:{-1,1})for(int i=0;i<3;i++)leg(d*5,h,d*(11+i*2),h-1,d*(8+i*3)+step,0);
        a.bead(0,h+5,10,9,coal);a.bead(0,h+6,9,8,mid);a.bead(0,h+6,7,7,low);
        a.patch(-10,h,21,4,bright);a.patch(-9,h,18,2,mid);
        for(int i=-6;i<=6;i+=3)a.patch(i,h+5,2,5,i%2?bright:low);
        a.patch(-7,h+7,15,1,Teal);a.bead(0,h+15,2,2,bright);a.pin(0,h+15,coal);
        for(int d:{-1,1}){
            int z=h+4+breath+d*step;
            a.bead(d*13,z,4,4,coal);a.bead(d*13,z,3,3,mid);
            thorn(d*12,z,d*17,z+6,bright);thorn(d*15,z-1,d*19,z+2,bright);
        }
    }else if(k==Bloom){
        int u=lean+step,h=19+breath;
        for(int d:{1,-1}){
            thorn(0,1,d*11,4,bright);thorn(0,1,d*6,7,mid);
            leg(0,8,d*10,12,d*14,9);
        }
        for(int i=-3;i<=3;i++)a.thread(i,1,u+i,h,i%3?low:mid);
        for(int j=0;j<7;j++){
            float z=6.28318f*j/7.f+breath*.12f;
            a.bead(u+int(7*std::cos(z)),h+int(7*std::sin(z)),4,4,0x783049);
            a.bead(u+int(8*std::cos(z)),h+int(8*std::sin(z)),3,3,j%2?0xeb9074:0xc64d63);
        }
        a.bead(u,h,6,6,coal);a.bead(u,h,4,4,mid);a.bead(u,h,2,3,coil?White:bright);
        a.patch(u,h-2,1,5,coal);
    }else if(k==Owl||k==Ray){
        int z=11+breath;
        for(int d:{1,-1}){
            int wing=k==Ray?22:17;
            for(int j=wing;j>=0;j--){
                int height=z+3+j*(coil?7:step*3)/11-j*j/56;
                int length=3+(wing-j)/3;
                if(k==Owl)length+=5-j%5;
                a.patch(d*j,height-length,1,length,low);
                a.patch(d*j,height-length+2,1,length*2/3,j%4?mid:bright);
                a.pin(d*j,height,shine);
                if(k==Ray&&j%5==0)thorn(d*j,height,d*(j+2),height-6,bright);
            }
        }
        if(k==Ray){
            for(int j=0;j<19;j++)a.pin(-j,z-4+j/2+int(2*std::sin(t*6+j*.6f)),bright);
            a.bead(0,z,7,5,low);a.bead(0,z,4,4,mid);
            for(int j=-2;j<=2;j++)a.pin(j,z,eye);
            thorn(0,z-3,0,z-7,shine);
        }else{
            a.bead(0,z+2,8,8,coal);a.bead(0,z+2,7,7,mid);
            for(int d:{1,-1}){
                thorn(d*4,z+6,d*8,z+11,bright);
                a.bead(d*3,z+2,3,3,shine);a.bead(d*3,z+2,2,2,coal);a.pin(d*3+1,z+2,eye);
                a.thread(d*2,z-3,d*4,z-8,Gold);
            }
            a.bead(0,z-1,1,2,Gold);a.patch(-1,z-7,3,3,bright);
        }
    }else if(k==Hart||k==Fox||k==Salamander){
        int h=8+breath,v=h+(k==Hart?10:5)+(coil?-3:1),u=7+lean;
        for(int d:{-1,1}){
            leg(5*d,h,6*d,h/2,7*d+step,0);leg(4*d,h,3*d,h/2,3*d-step,1);
        }
        a.bead(0,h+2,10,6,coal);a.bead(0,h+2,9,5,low);a.bead(-1,h+4,7,2,mid);
        for(int i=-7;i<5;i+=3)a.thread(i,h+5,i+2,h,bright);
        if(k==Fox){
            for(int n=-1;n<=1;n++)for(int i=0;i<11;i++){
                int z=h+2+i+i*n/2+int(2*std::sin(t*3+i*.2f+n));
                a.bead(-6-i,z,2,2,i>8?shine:i%3?mid:bright);
            }
        }else if(k==Salamander){
            for(int i=-8;i<=4;i+=3)thorn(i,h+6,i-3,h+12+step,eye);
            for(int i=0;i<14;i++)a.patch(-9-i,h-1+int(2*std::sin(i*.33f+t*4)),1,5-i/4,mid);
        }else{
            for(int j=0;j<4;j++)a.thread(u-4+j,h+1,u-3+j,v,mid);
            for(int d:{-1,1}){
                int q=u-1;
                thorn(q,v+3,q+d*9,v+13,bright);thorn(q+d*4,v+8,q+d*5,v+14,shine);
                thorn(q+d*7,v+10,q+d*12,v+10,bright);
            }
        }
        a.bead(u,v,6,5,coal);a.bead(u,v,5,4,mid);a.patch(u+2,v-3,7,3,bright);
        a.patch(u+1,v,3,2,coal);a.pin(u+2,v,eye);
        if(k==Fox)for(int d:{-1,1})thorn(u+d*3,v+3,u+d*5,v+9,shine);
        a.patch(u+7,v-2,2,2,coal);a.pin(u+4,v-4,shine);
    }else{
        int h=20+breath,u=lean;
        for(int d:{-1,1}){
            int p=d*4+step*d;
            leg(d*3,9,p,5,p+d,0);
        }
        int w=k==Usurer?9:6;
        for(int j=0;j<15;j++){
            int twist=u*j/14,d=w-j/5;
            twist+=int(std::sin(t*3+j*.3f));
            twist=std::clamp(twist,-4,4);
            r.rect(x+(e.facing*twist-d)*zoom,y-(5+j)*zoom,(2*d+1)*zoom,zoom,j%5?low:mid);
        }
        a.bead(u,h,6,6,coal);a.bead(u,h+1,5,5,mid);
        a.bead(u+1,h,4,3,bright);a.patch(u-3,h,9,2,coal);a.pin(u+3,h,eye);a.pin(u-1,h,eye);
        if(k==Banner){
            a.patch(-9,0,2,34,0xc19460);a.patch(-9,31,2,3,Gold);
            for(int i=0;i<17;i++){
                int v=31+int(std::sin(i*.4f+t*4)*2);
                a.patch(-10-i,v-8+i%3,1,9-i%3,i%5?0x933945:bright);a.pin(-10-i,v,Gold);
            }
            int reach=firing?33:19;
            a.patch(-7,10,reach+6,2,0xaf815d);thorn(reach-3,11,reach+7,11,shine);
            a.bead(7,13,5,9,mid);a.patch(6,6,2,15,shine);a.patch(3,13,9,1,shine);
        }else if(k==Usurer){
            a.bead(-5,h+3,3,3,0x795447);a.bead(u+6,h-1,3,2,mid);a.pin(u+9,h-1,White);
            a.patch(5,h-5,2,3,shine);
            a.thread(-8,7,-15,5,mid);a.thread(-15,5,-19,11,bright);
            for(int j=0;j<3;j++){
                int v=8+j*3;
                a.bead(8+j,v,4,2,0xaa643a);a.patch(6+j,v+1,5,1,Gold);
            }
        }else if(k==Sexton){
            a.patch(-6,h+5,12,3,low);a.patch(-8,h+4,16,1,Gold);
            a.patch(-11,1,2,32,mid);a.patch(-13,31,14,2,bright);
            for(int j:{-12,-6,0}){a.thread(j,30,j,27,Gold);a.bead(j,27,2,2,0xc99453);a.pin(j,27,White);}
            a.bead(7,14+step,4,4,coal);a.patch(5,13+step,5,3,Teal);
        }else{
            for(int d:{1,-1}){
                int z=13+d*step;
                a.thread(d*5,16,d*11,z,bright);a.bead(d*11,z,2,2,shine);
                a.thread(d*11,z+2,d*12,32-d*step,mid);
                a.thread(d*5,3,d*7,32-d*step,mid);
            }
            a.thread(-14,32+step,14,32-step,bright);a.patch(0,26,1,7,Gold);
            a.jewel(0,11,Teal);
        }
    }
}
#include "render_rites.inc"
void pressure(Renderer&r,const Game& g,const Enemy&e){
    if(!e.rite.active||e.dead)return;
    using C=uint32_t;
    int cx=int(g.cameraX),cy=int(g.cameraY);
    auto v=wild::pattern(e);
    auto& s=e.rite;
    C rune=s.spirit?0x9bf3eb:0xffd389;
    // The same line segments and radii drive contact damage.
    for(int i=0;i<v.size;i++){
        auto& a=v.attacks[i];if(!a.visible(s.elapsed))continue;
        bool live=a.live(s.elapsed);
        int u=int(a.x)-cx,z=int(a.y)-cy,x=int(a.x2)-cx,y=int(a.y2)-cy;
        int dx=x-u,dy=y-z;
        float len=std::max(1.f,std::hypot(float(dx),float(dy)));
        int w=int(a.radius);
        C accent=mix(riteInk(e.kind-10),0xffe0c2,.27f);
        if(!live){
            float q=std::clamp(1-(a.start-s.elapsed)/1.21f,0.f,1.f);
            C hue=mix(0x915665,accent,q);
            for(int d:{-1,1}){
                int px=int(d*w*dy/len),py=-int(d*w*dx/len);
                for(int j=0;j<len;j+=6){
                    int h=int(u+px+j*dx/len),b=int(z+py+j*dy/len);
                    r.line(h,b,h+int((2+q*2)*dx/len),b+int((2+q*2)*dy/len),hue);
                }
            }
            diamond(r,x,y,4,Ink);diamond(r,x,y,3,hue);diamond(r,x,y,1,Ink);
            for(int m=0;m<3;m++){
                float f=std::fmod(q*1.5f+m*.33f,1.f);
                diamond(r,u+int(f*dx),z+int(f*dy),1,hue);
            }
        }else{
            liveStrike(r,e.kind-10,i,u,z,x,y,w,s.elapsed);
        }
    }
    if(s.elapsed>=1.24f)return;
    int x=int(s.seal)-cx,y=int(s.y)-28-cy;
    int count=std::max(0,int((1-s.elapsed/1.24f)*48));
    C accent=g.spirit==s.spirit?rune:0xf1818a;
    r.circle(x,y,16,0x16162a);sigil(r,x,y,e.kind,accent,12);
    for(int i=0;i<count;i++){
        float t=6.283185f*i/48-1.5707963f;
        diamond(r,x+int(18*std::cos(t)),y+int(18*std::sin(t)),1,accent);
    }
    for(int d:{-1,1}){
        r.line(x+24*d,y,x+30*d,y-4,rune);
        r.line(x+24*d,y,x+30*d,y+4,rune);
    }
    r.glow(x,y,40,accent,.19f);
}
void beastWarning(Renderer&r,const Enemy& e,int x,int y,int ax,int ay,bool spirit){
    using namespace wild;
    uint32_t hue=e.breed==Fox&&spirit?Teal:0xf18572;
    auto lane=[&](int a,int b,int u,int v){
        int n=std::max(1,std::max(std::abs(a-u),std::abs(b-v))/6);
        for(int j=0;j<n;j++)r.rect(a+(u-a)*j/n,b+(v-b)*j/n,2,1,hue);
        diamond(r,u,v,3,hue);diamond(r,u,v,1,Ink);
    };
    int f=e.facing;
    switch(e.breed){
    case Railjaw:lane(x,y-7,x+f*125,y-7);lane(x+f*125,y-14,x+f*76,y-29);break;
    case Rivet:
        hue=spirit?Teal:Gold;
        for(int d:{-1,1})lane(ax+d*22,ay-6,ax+d*22,ay-68);
        break;
    case Kite:
        for(int d:{-1,1})lane(x,y-16,ax,ay-11+d*24);
        break;
    case Shroud:
        hue=spirit?Teal:Gold;
        for(int h:{-28,6})for(int d:{-1,1})lane(ax+118*d,ay+h,ax,ay+h);
        break;
    case Shell:case Banner:case Hart:
        lane(x,y-6,x+f*(e.breed==Banner?136:172),y-6);break;
    case Bloom:case Salamander:
        for(int k:{-1,0,1})lane(ax-13+k*34,ay-4,ax+13+k*34,ay-4);
        break;
    case Fox:
        if(spirit)diamond(r,x,y-11,3,Teal);else lane(ax+38*f,ay-27,ax+38*f,ay-2);break;
    case Sexton:case Puppet:
        for(int d:{1,-1})lane(ax+99*d,ay-(e.breed==Puppet?14:77),ax,ay-14);
        break;
    default:lane(x,y-16,ax,ay-12);break;
    }
}

void twinKnot(Renderer& r,const Game&g,const Enemy&e,int x,int floor){
    bool winding=e.phase==1&&e.telegraph>0&&e.bound<=0;
    bool torn=e.seam>0;
    int y=floor-(e.kind==3?48:44),gap=torn?9:winding?6:3;
    float t=g.reducedMotion?0:g.time;
    for(int d:{-1,1}){
        uint32_t ink=d>0?Teal:Gold;
        int a=x+d*gap;
        if(torn||winding)r.glow(a,y,12,ink,.23f+.06f*std::sin(t*13));
        if(!torn)r.line(a,y,x,y-2*d,ink);
        diamond(r,a,y,winding?5:4,Ink);diamond(r,a,y,winding?4:3,ink);
        diamond(r,a,y,winding?2:1,winding?White:Ink);
        if(torn){
            r.line(a,y,a+3*d,y+5,ink);
            r.line(a,y,a+4*d,y-3,ink);
        }
    }
    if(winding){
        r.rect(x-4,y-5,9,11,Ink);r.text(x-2,y-3,"Q",White);
    }else if(torn){
        diamond(r,x,y,4,Ink);diamond(r,x,y,3,White);
        r.rect(x-10,y+7,20,2,Ink);r.rect(x-10,y+7,int(20*e.seam/1.6f),1,Teal);
    }
}

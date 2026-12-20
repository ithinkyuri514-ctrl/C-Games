// All hit tests use wild::Volley. Give each line its own material *inside*
// the same capsule and keep a continuous, high-contrast hot rim.
uint32_t riteInk(int id){
    constexpr uint32_t hues[]={0xff9745,0xb9a4fa,0xff6986,0xff5266,0x4ddbee,
        0xfb5079,0x9b99ff,0xf67245,0xff8231,0x6fd2ff,0xb379ee,0xccee65,
        0x5bdad7,0xffb443,0xff5773};
    return id==23?0xffaf5b:id>=15?wake::path(id-15).color:hues[std::clamp(id,0,14)];
}
void liveStrike(Renderer&r,int id,int index,int u,int v,int x,int y,int w,float elapsed){
    using C=uint32_t;
    int dx=x-u,dy=y-v,tick=int(elapsed*75);
    float length=std::max(1.f,std::hypot(float(dx),float(dy)));
    float co=dx/length,si=dy/length;
    C base=riteInk(id),deep=mix(base,0x390e38,.58f),lit=mix(base,0xfff6bd,.48f);
    if(id==14&&index%2)base=Teal;
    int l=std::max(0,std::min(u,x)-w),h=std::min(r.width-1,std::max(u,x)+w);
    int top=std::max(0,std::min(v,y)-w),bottom=std::min(r.height-1,std::max(v,y)+w);
    // The along/across coordinates prevent gaps on diagonal strokes.
    for(int j=top;j<=bottom;j++)for(int i=l;i<=h;i++){
        float along=(i-u)*co+(j-v)*si;
        float across=(i-u)*si-(j-v)*co;
        float end=std::max({-along,0.f,along-length});
        float rr=end*end+across*across;
        if(rr>w*w)continue;
        int q=int(along)+tick,offset=std::abs(int(across));
        bool hot=rr>=(w-1)*(w-1);
        C colour=deep;
        if(hot)colour=(q%5?lit:base);
        else{
            float norm=std::abs(across)/w;
            int ripple=int(std::sin(q*.22f+index)*w*.44f);
            int braid=std::abs(int(across)-ripple);
            switch(id){
            case 0:case 8:case 14: // clinker, bellow fire, temper
                colour=norm<.32f?White:braid<3?lit:norm<.65f?base:deep;
                if(hash(i/3,(j+tick)/4)%13==0)colour=lit;
                break;
            case 1:case 4:case 12: // falling chord / drowned cistern / mirrors
                colour=braid<2?White:norm<.65f?base:deep;
                if((q+offset*2)%19<3)colour=lit;
                if(id==12&&norm<.34f)colour=0xd3ffff;
                break;
            case 2:case 5:case 11: // branching horn and briar
                colour=braid<2?White:std::abs(int(across)+ripple)<2?base:deep;
                if(std::abs(q%17-8)+offset<7)colour=lit;
                if(offset==0)colour=base;
                break;
            case 3: // twin needles, trailing silk
                colour=(offset==0||braid==0)?White:braid<3?base:deep;break;
            case 6: // pages streaming down the line
                colour=(q%19<4||norm>.7f)?base:(q%4==0&&offset%4)?lit:0x43234e;
                if(braid==0)colour=White;
                break;
            case 7:case 10:case 13: // spear heads, lids, brass checks
                colour=offset==0?White:norm<.46f?base:deep;
                if((q+offset)%18<3)colour=lit;
                break;
            default: // moving stars along the rotating spars
                colour=braid<2?base:deep;
                if(offset<=1||std::abs(q%18-9)+offset<6)colour=White;
                break;
            }
        }
        r.pixel(i,j,colour);
    }
    for(int j=0;j<length;j+=17){
        int a=int(u+co*j),b=int(v+si*j);
        r.glow(a,b,2*w+8,base,.23f);
        float s=index*3+j*.67f+elapsed*8;
        int z=int((w+4)*std::sin(s));
        int px=int(a+si*z),py=int(b-co*z)-int(std::fmod(tick+j*1.53f,17.f));
        if(id==4||id==12){
            r.circle(px,py,2,base);r.circle(px,py,1,deep);r.pixel(px+1,py-1,White);
        }else if(id==5){
            diamond(r,a,b,3,0xff8597);diamond(r,a,b,1,White);
        }else{
            r.line(px,py,px+1,py-2,base);r.pixel(px,py,White);
        }
    }
    diamond(r,x,y,std::max(2,w/3),White);
}

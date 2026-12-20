// The head, handguard and pivot are drawn around the same grasp point used
// in the forge preview. Bows and pole arms remain legible on a dark ridge.
void forgedWeapon(Renderer& r,int x,int y,Weapon weapon,int f,bool striking){
    using C=uint32_t;
    C copper=0xbc7d53,steel=0x7b9da4,ivory=0xeaf4df;
    C color=pack::gear(pack::Group::Arms,int(weapon)).color;
    auto stroke=[&](int u,int v,int a,int b,C ink){r.line(x+u*f,y+v,x+a*f,y+b,ink);};
    auto pin=[&](int u,int v,int size,C c){diamond(r,x+u*f,y+v,size,c);};
    switch(weapon){
    case Weapon::Talons:
        for(int j=0;j<2;j++){
            int px=(j?-11:1),v=j?-4:1,len=striking?21:11,up=striking?1:9;
            for(int d=-1;d<=1;d++)stroke(px,v+d,px+len,v-up,d==0?ivory:d<0?color:steel);
            stroke(px-2,v-3,px+3,v+3,copper);pin(px,v,1,Gold);
        }
        break;
    case Weapon::Sunwheel:
        if(!striking){
            int u=x+f*6;
            r.circle(u,y-4,9,0xa95333);r.circle(u,y-4,7,Gold);r.circle(u,y-4,6,0x342434);
            for(int j=0;j<6;j++){
                float a=j*1.047197f;
                int p=u+int(std::cos(a)*8),q=y-4+int(std::sin(a)*8);
                r.line(u,y-4,p,q,Gold);r.line(p,q,p-int(5*std::sin(a)),q+int(5*std::cos(a)),ivory);
            }
            diamond(r,u,y-4,2,ivory);
        }break;
    case Weapon::Scattergun:
        for(int j=0;j<5;j++){
            stroke(-6,j,11,j-4,j==0?copper:0x693c30);
            stroke(4,j-5,20,j-7+(striking?0:-2),j==0?ivory:j==1?steel:0x31384c);
        }
        stroke(15,-8,17,-3,Gold);stroke(4,-6,6,-1,copper);pin(1,-5,2,Gold);
        if(striking){pin(23,-6,5,Gold);r.glow(x+f*23,y-6,21,0xff7a32,.24f);}break;
    case Weapon::Lance:case Weapon::Harpoon:{
        bool hook=weapon==Weapon::Harpoon;
        int len=striking?(hook?30:64):15,rise=striking?1:25;
        for(int j=-1;j<=1;j++)stroke(-len/3+j,rise/3,len+j,-rise,j==0?copper:0x43323b);
        pin(len,-rise,3,color);
        int a=len+(striking?14:5),b=-rise-(striking?1:8);
        for(int j=-2;j<=2;j++){
            stroke(len+(striking?0:j),-rise+(striking?j:0),a,b,j==0?ivory:steel);
        }
        if(hook){
            for(int d:{-1,1}){
                stroke(a,b,len+(striking?0:d*5),-rise+(striking?d*5:0),color);
                stroke(len,-rise,len+(striking?0:d*5),-rise+(striking?d*5:0),ivory);
            }
            stroke(-5,6,-8,9,color);pin(-8,9,1,ivory);
        }else{
            stroke(len,-rise,len-7,-rise+1,0xd34e46);
            stroke(len,-rise+1,len-9,-rise+4,0xbb393e);
        }
        break;}
    case Weapon::BellShield:{
        int a=x+f*(striking?10:4);
        for(int j=-12;j<12;j++){
            int w=std::min({8,12-j,12+j+2});
            r.rect(a-w,y+j-3,w*2+1,1,0x6c5048);
            r.rect(a-w+1,y+j-3,w,1,0x3e5266);
            r.pixel(a-w,y+j-3,Gold);r.pixel(a+w,y+j-3,Gold);
        }
        r.line(a,y-13,a,y+7,copper);
        diamond(r,a,y-3,5,Gold);diamond(r,a,y-3,3,0x473341);diamond(r,a,y-4,1,White);break;}
    case Weapon::StormRod:{
        int a=striking?21:5,b=striking?-7:-23;
        stroke(-a/3,-b/3,a,b,steel);stroke(1-a/3,-b/3,a+1,b,copper);
        for(int d:{-1,1}){
            stroke(a,b+4,a+5*d,b-2,ivory);stroke(a+5*d,b-2,a+3*d,b-7,steel);
        }
        pin(a,b-4,4,color);pin(a,b-4,2,ivory);r.glow(x+a*f,y+b-4,14,color,.23f);break;}
    case Weapon::Censer:{
        int d=striking?31:10,h=striking?-10:4;
        for(int j=0;j<=d;j++){
            int u=h*j/d+int(4*std::sin(j*3.14159f/d));
            r.pixel(x+j*f,y+u,j%3?copper:ivory);
        }
        pin(d,h,7,0x733a33);pin(d,h,5,copper);pin(d,h,3,Gold);
        stroke(d-6,h-3,d+6,h-3,Gold);stroke(d-4,h+3,d+4,h+3,steel);
        r.glow(x+d*f,y+h,18,color,.18f);break;}
    default:break;
    }
}

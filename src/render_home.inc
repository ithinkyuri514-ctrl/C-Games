#include "render_stage.inc"
#include "render_acting_duet.inc"
#include "render_home_people.inc"
#include "render_apricot.inc"
#include "render_home_hands.inc"
#include "render_home_land.inc"
#include "render_home_yard.inc"
#include "render_home_river.inc"
#include "render_home_sailing.inc"
#include "render_kitchen.inc"
#include "render_home_movie.inc"
struct HomePort {
    Renderer& r;const Game& g;
    void coast(int cx,int cy){
        if(g.roomId!=0||cy>492||cx<7330)return;
        int u=8400-cx,v=416-cy;
        float t=g.reducedMotion?2.f:g.time;
        Shipyard h(r,t);h.z=1;h.x=u;h.y=v;
        for(int k=-2;k<=2;k++){
            h.seg(k*12,-2,k*12+23,2,0x5a3340,4);
            h.seg(k*12,-4,k*12+18,-1,0xcb7545);
        }
        for(int j:{-16,48,287}){
            int floor=j==-16?0:32;
            h.post(j,floor,62,true,!g.spirit);
        }
        bool done=g.save.bell.home.launched;
        if(!g.spirit){
            if(!done)FerryFolk{{r,u+9,v,1,1}}.apricot(t,false);
            h.skiff(u+155,v+11+int(2*std::sin(t*2)),1,1,done,true);
            h.seg(51,-6,82,4,0xc2865b,2);
        }else{
            h.seg(-16,-37,47,-18,0x53baae);h.seg(47,-18,288,-11,0x4a6476);
            for(int j:{0,36,83,115,198}){
                Carving{{r,u+j,v-19+int(3*std::sin(t+j)),1,1}}.token(false,true);
            }
        }
        if(g.save.bosses[2]){
            diamond(r,u,v-61,5,Ink);
            diamond(r,u,v-61,3,g.spirit?Teal:done?Muted:Gold);
        }
    }
};

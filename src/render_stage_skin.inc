    void leg(P foot,bool front){
        P start{hip.u+(front?3:-4),hip.v},ankle{foot.u-heelLift/2,foot.v-4-heelLift};
        P knee=acting::bend(start,ankle,girl?15.f:16.f,girl?14.f:16.f,1);
        if(resting)knee={hip.u-16+(front?2:-4),hip.v+3};
        C hose=front?0x42354b:0x2e243e;
        pen(ink,{start,knee,ankle},11);pen(hose,{start,knee,ankle},8);
        seg(knee.u-3,knee.v-3,knee.u,knee.v,front?edge:slate,2);
        seg(knee.u+1,knee.v+1,ankle.u+3,ankle.v,dark,2);
        int u=foot.u,v=foot.v;
        if(heelLift){
            int h=heelLift;
            fill(ink,{{u-8,v-11-h},{u+2,v-13-h},{u+4,v-h},{u-6,v},{u-10,v},{u-11,v-4},{u-8,v-8}});
            fill(front?0x813b33:plum,{{u-7,v-10-h},{u+1,v-11-h},{u+2,v-2-h},{u-9,v-1},{u-9,v-4},{u-6,v-7}});
            seg(u-7,v-9-h,u+1,v-11-h,front?bronze:brown,2);
            seg(u-9,v-4,u-5,v-5,front?amber:brown);
            b(u-5,v-9-h,2,2,bone);seg(u-6,v-1,u+3,v-h-1,brown);
            return;
        }
        fill(ink,{{u-6,v-12},{u+5,v-12},{u+4,v-1},{u+3,v},{u-10,v},
                  {u-10,v-4},{u-5,v-7}});
        fill(front?0x813b33:plum,{{u-4,v-11},{u+3,v-11},{u+3,v-2},{u-8,v-2},{u-7,v-4},{u-3,v-5}});
        b(u-5,v-10,9,2,front?bronze:brown);b(u-7,v-4,5,1,front?amber:brown);
        b(u-3,v-9,2,2,front?bone:bronze);seg(u-1,v-7,u+2,v-5,scar);
    }
    void arm(P hand,bool front){
        P shoulder{chest.u+(front?5:-6),chest.v+4};
        float a=girl?17.f:19.f;
        P joint=acting::bend(shoulder,hand,a,a,-1);
        P cuff=acting::move(joint,hand,.67f);
        C trim=front?edge:slate;
        pen(ink,{shoulder,joint,hand},12);
        seg(shoulder.u,shoulder.v,joint.u,joint.v,front?cloth:dark,10);
        seg(joint.u,joint.v,hand.u,hand.v,front?dark:navy,9);
        seg(shoulder.u-3,shoulder.v-2,joint.u-3,joint.v-3,trim,2);
        seg(joint.u-2,joint.v-3,cuff.u-2,cuff.v-2,front?cloth:dark,3);
        seg(joint.u-3,joint.v-2,joint.u+2,joint.v-4,trim);
        seg(joint.u-4,joint.v,joint.u+1,joint.v-2,shadow);
        oval(cuff.u,cuff.v,5,5,ink);oval(cuff.u,cuff.v,4,4,front?bronze:brown);
        oval(cuff.u,cuff.v,3,3,front?cloth:dark);
        b(cuff.u-3,cuff.v-2,3,1,glint);
        if(girl){
            for(int j=0;j<5;j++)p(joint.u+int(hash(j,5)%8)-4,joint.v+int(hash(3,j)%6)-3,bone);
        }else{
            int u=shoulder.u,v=shoulder.v;
            oval(u,v,7,7,ink);oval(u,v,6,6,front?cloth:dark);
            pen(trim,{{u-6,v},{u-4,v-4},{u,v-6},{u+4,v-4}},2);
            pen(dark,{{u-2,v+5},{u+2,v+4},{u+4,v+1}});
            if(front){b(u,v,3,3,bronze);p(u,v,glint);}
        }
        // An open hand points along the forearm. The thumb remains
        // opposed on the inner side, including on the falling pose.
        int u=hand.u,v=hand.v;
        float dx=float(u-cuff.u),dy=float(v-cuff.v),d0=std::max(1.f,std::sqrt(dx*dx+dy*dy));
        dx/=d0;dy/=d0;
        if(wrist!=0&&front){dx=-1.f;dy=wrist>1?-.26f:.19f;}
        if(front&&loose){dx=pointX;dy=pointY;}
        oval(u,v,5,4,ink);oval(u,v,4,3,half);
        for(int j=-2;j<=2;j+=2){
            int reach=(wrist||loose)&&front?(j==0?9:j<0?6:7):4;
            if(front)reach=acting::between(reach,2,clasp);
            float s=front?j*(1.f+spread):float(j);
            int x1=u+acting::px(dx*reach-dy*s),y1=v+acting::px(dy*reach+dx*s);
            int x0=u-acting::px(dy*j),y0=v+acting::px(dx*j);
            seg(x0,y0,x1,y1,shadow,3);
            seg(x0,y0,x1,y1,j==0?skin:half,2);
            p(x1,y1,light);
        }
        seg(u,v,u+acting::px(3*dy+2*dx),v+acting::px(-3*dx+2*dy),skin,2);
        if(front&&clasp>.46f){
            pen(shadow,{{u-4,v},{u-4,v+3},{u,v+4},{u+3,v+2}});
            pen(skin,{{u-4,v-1},{u-3,v+1},{u+1,v+2}},2);
            for(int j=-3;j<=1;j+=2){p(u+j,v+1,light);p(u+j+1,v+2,brown);}
            seg(u-2,v-3,u-4,v,light,2);
        }
        if(front&&wet)p(u-2,v,ice);
    }
    void clothes(){
        int a=chest.u,v=chest.v,l=hip.u,h=hip.v;
        int end=resting?h+7:h+13,fan=air/2;
        fill(ink,{{a-9,v-1},{a+9,v-2},{a+15,v+5},{l+10,h-3},
                {l+17+fan,end},{l+4,end-1},{l,end-6},{l-4,end},{l-14,end+1},
                {l-11,h-4},{a-13,v+7}});
        fill(cloth,{{a-8,v+2},{a+9,v+1},{a+13,v+7},{l+8,h-3},
                {l+14+fan,end-2},{l+5,end-3},{l,end-10},{l-5,end-3},{l-12,end-2},
                {l-9,h-4},{a-11,v+6}});
        fill(dark,{{a+4,v+7},{a+10,v+9},{l+7,h-1},{l+10+fan,end-3},{l+2,h+3}});
        pen(edge,{{a-10,v+5},{l-8,h-3},{l-11,end-3}},2);
        if(girl){
            fill(0xf6b775,{{a-10,v+5},{a+2,v+8},{l+3,h-5},{l+9,end-2},{l-12,end-1},{l-8,h-4}});
            pen(bone,{{a-9,v+6},{a-5,v+6},{a+1,v+3},{a+2,v-2}});
            b(l-8,h,10,8,0xbc7152);b(l-7,h+2,8,5,light);b(l-8,h+1,10,1,bone);
            for(int j=0;j<8;j++)p(l-9+hash(j,2)%14,h+int(hash(7,j)%9),bone);
        }else{
            fill(woman?0xa5553c:0x272138,{{a-8,v+3},{a-3,v+4},{l+2,h+7},{l-9,h+7}});
            seg(a-9,v+7,l-4,h+6,woman?bronze:edge);
            seg(a+8,v+2,l-6,h-4,ink,6);seg(a+8,v+2,l-6,h-5,brown,4);
            seg(a+6,v+2,l-7,h-5,bronze);
            for(int j=0;j<3;j++)p(l-7+(j%2),h+2*j,amber);
            pen(woman?mist:bronze,{{l-11,end-2},{l-4,end-3},{l,end-8},{l+5,end-3},{l+12,end-1}});
            b(l+8,h-6,8,11,ink);b(l+9,h-5,6,8,brown);b(l+9,h-4,6,3,bronze);p(l+11,h-2,amber);
            if(woman){seg(l+12,h-12,l+14,h+2,slate,4);b(l+10,h-12,5,2,amber);}
        }
        seg(l-10,h-5,l+9,h-5,ink,6);seg(l-10,h-5,l+9,h-5,girl?scar:brown,4);
        seg(l-10,h-7,l+7,h-7,girl?pink:bronze);
        if(!girl){b(l-8,h-8,6,6,bronze);b(l-7,h-7,4,4,ink);b(l-7,h-6,3,1,amber);}
    }
    void scarf(){
        int a=chest.u,h=chest.v+2;
        C cloth0=girl?red:woman?0x9b3743:0xb02442;
        if(!girl){
            int u=a+(woman?20:35),v=h+(woman?13:-4)+air;
            if(wet)v-=10;
            if(resting){u=a+16;v=h+18;}
            P fold{a+15,h+3+air/2},tip{u,v};
            pen(ink,{{a,h},fold,tip},6);pen(cloth0,{{a,h},fold,tip},4);
            seg(fold.u,fold.v-2,tip.u,v-2,pink);
            seg(tip.u-4,v+1,tip.u+6,v+air-3,red,2);
            seg(tip.u-2,v+1,tip.u+3,v+air/2+2,scar);
        }
        pen(ink,{{a-10,h-1},{a-5,h+3},{a+4,h+1},{a+10,h-2}},girl?6:9);
        pen(cloth0,{{a-10,h-1},{a-5,h+2},{a+4,h+1},{a+10,h-2}},girl?4:7);
        pen(pink,{{a-10,h-2},{a-6,h},{a+3,h-2},{a+9,h-4}});
        if(!girl){
            for(int j=0;j<7;j++)p(a-8+j*2,h+4-j/3,j%2?bronze:bone);
            if(!woman){
                oval(a-9,h+5,4,3,ink);oval(a-9,h+5,3,2,bronze);
                b(a-9,h+4,3,2,glint);p(a-11,h+5,scar);
                pen(amber,{{a-7,h+4},{a-5,h+2},{a-3,h+2}});
            }
        }
    }

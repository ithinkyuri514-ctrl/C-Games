// She has her own silhouette at the bedside. There is flour on her cheek
// and on one sleeve, and a repair in red along the seam of her linen cap.
struct YoungBaker:Scrawl {
    float t;
    YoungBaker(Renderer& rr,int u,int v,int s,float now):Scrawl{rr,u,v,s,1},t(now){}
    static constexpr C ink=0x16132a,shadow=0x543040,ginger=0x9c423a,copper=0xe77a40,
        roll=0xf9b567,flour=0xffebb5,ribbon=0xae3640,linen=0xfac883,cheek=0xea8356,
        dough=0xffb26c,heat=0xd6674d,ear=0xb34841,sleeve=0x533b55;
    void portrait(float joy,float worry,float focus,acting::Delivery voice={},float gasp=0){
        using acting::px;
        int oldX=x,oldY=y;
        float breath=1.32f*std::sin(t*2.1f)-gasp*2.24f;
        int look=px(2.7f*focus);
        float nod=breath*.74f+2.71f*focus+1.6f*worry+.62f*voice.stress;
        int blink=std::max(acting::blink(t,1.07f),int(joy>.62f&&acting::beat(t,2.03f,2.41f,2.93f)>.45f)*2);
        y+=px(breath*z*.71f);
        fill(ink,{{-30,85},{-15,74},{10,59},{31,65},{60,81},{69,121},{-54,121},{-50,103}});
        fill(sleeve,{{-25,89},{18,70},{44,78},{55,85},{65,122},{-48,122},{-47,105}});
        fill(0x906068,{{29,74},{46,81},{54,86},{62,107},{41,90},{35,91},{30,86}});
        pen(0xd59266,{{45,84},{52,88},{61,106}},2);
        pen(0x32213c,{{29,83},{44,91},{35,104},{34,119}},4);
        pen(0x352338,{{49,94},{42,102},{47,101},{40,111}},2);
        fill(0xba7461,{{-34,92},{-20,81},{-18,87},{9,91},{21,80},{29,91},{20,104},{22,119},{-47,119}});
        fill(linen,{{-35,94},{-26,85},{-22,91},{5,95},{14,87},{21,84},{19,93},{10,102},{15,119},{-49,119}});
        pen(flour,{{-45,108},{-34,95},{-27,93},{-14,96},{6,97}},3);
        fill(ear,{{-11,58},{14,51},{21,82},{8,92},{-10,88}});
        fill(cheek,{{-8,66},{4,66},{13,85},{1,90},{-9,81}});
        pen(ribbon,{{-20,81},{-3,85},{17,79},{29,71}},6);
        pen(copper,{{-19,79},{-3,83},{10,79}},2);
        for(int n=0;n<23;n++){
            int a=32+int(hash(n,4)%26),v=94+int(hash(n,5)%12);
            b(a,v,n%3?1:2,1,n%2?linen:flour);
        }
        y=oldY+px(z*nod);x-=px(z*(2.96f*focus-2.14f*gasp));
        // Braided loop and bow.
        for(int j=6;j>=0;j--){
            int a=30+(j&1)*4+j/2+px(j*(.19f*std::sin(2.5f*t-.2f*j)+.4f*gasp)),v=43+j*6;
            oval(a,v,8-j/3,7,ink);
            fill(ginger,{{a-7,v-2},{a+1,v-5},{a+6,v+2},{a+2,v+5}});
            pen(copper,{{a-3,v-2},{a+3,v+2},{a+3,v+4}});
        }
        pen(ribbon,{{36,75},{48,73},{46,79},{35,76},{30,81},{24,77},{34,73}},4);
        b(34,72,5,5,0xe45436);b(35,72,2,1,flour);
        // Round cheek, faint freckles and two flour marks.
        fill(ink,{{-29,19},{0,11},{28,21},{20,47},{9,59},{-6,71},{-17,72},{-24,69},{-27,65},{-28,58},{-35,49},{-34,26}});
        fill(heat,{{-30,25},{5,18},{20,30},{16,52},{-2,65},{-17,70},{-23,66},{-30,54},{-33,47}});
        fill(dough,{{-30,24},{-2,21},{4,38},{-5,53},{-6,58},{-15,68},{-22,66},{-27,57},{-32,53},{-34,46}});
        fill(roll,{{-30,27},{-21,25},{-25,39},{-33,42}});
        pen(flour,{{-32,32},{-33,45},{-36,50},{-33,51}},2);
        pen(shadow,{{-36,52},{-31,53},{-30,52}});
        oval(-9,51,9,4,cheek);
        pen(0xf79361,{{-17,54},{-9,56},{-6,54}});
        for(int n=0;n<10;n++)p(-18+(n*7)%14,48+int(hash(n,1)%6),n%2?ear:flour);
        pen(flour,{{-11,55},{-8,53},{-6,53}},2);b(-6,56,2,1,flour);
        // Brows are raised on the first question and settle at the reply.
        int brow=px(3*worry+2*gasp+voice.stress);
        pen(shadow,{{-29,31-brow},{-23,29-brow},{-17,28+brow/2},{-12,31}},2);
        pen(heat,{{-26,32-brow},{-22,30-brow},{-17,30+brow/2}});
        if(blink==2){
            int arc=px(3*joy);
            pen(ink,{{-30,37},{-26,40-arc},{-22,41-arc},{-14,39-arc},{-12,37}},2);
            pen(flour,{{-24,43-arc},{-21,44-arc},{-17,43-arc}});
        }else{
            int h=34+blink*5+px(joy)-int(gasp>.34f);
            int a=-25+px(3.6f*focus+.68f*acting::beat(t,1.8f,2.02f,2.68f));
            for(int v=h;v<45;v++){
                int l=-29+std::max(0,h+3-v)+std::max(0,v-43);
                int w=-14-std::max(0,v-41)-std::max(0,h+2-v);
                for(int u=l;u<=w;u++){
                    int dx=u-a,dy=v-39-look,d2=dx*dx+dy*dy;
                    C col=d2>23?0xffe9b8:d2>10?shadow:ink;
                    if(d2<18&&dy>=2)col=copper;
                    if(dx>=-2&&dx<=-1&&dy<=-1&&dy>=-2)col=flour;
                    if(dx==1&&dy==1)col=roll;
                    p(u,v,col);
                }
            }
            pen(ink,{{-30,h+4},{-27,h+1},{-21,h},{-15,h+1},{-12,h-1}},2);
            seg(-15,h+1,-12,h+2,shadow);
            seg(-24,46,-17,45,ear);seg(-23,47,-19,46,flour);
            if(worry>.5f){
                b(-20,44,5,1,flour);b(-18,45,3,1,0x9ecece);p(-16,46,flour);
                if(look>1)b(-17,46,1,2,0xffce95);
            }
        }
        int mouth=voice.mouth;
        if(!mouth&&gasp>.58f)mouth=3;
        int open=mouth==2?4:mouth==3?3:mouth?2:0;
        int smile=px(4*joy-worry);
        if(mouth){
            int w=mouth==3?6:10;
            fill(shadow,{{-29,58},{-25,57},{-29+w,58-smile},{-30+w,58+open-1},{-26,58+open},{-28,58+open-1}});
            if(mouth==2||mouth==4)b(-27,58,6,1,flour);
            if(open>2)b(-26,57+open,w-5,1,0xe7745a);
        }
        pen(shadow,{{-29,58},{-24,58},{-19,59-smile},{-17,59-smile}});
        b(-26,59+open,5,1,heat);b(-25,60+open,3,1,roll);
        if(joy>.56f)p(-15,55,flour);
        pen(flour,{{-27,62},{-25,65},{-21,67}});
        // Copper locks tucked under the kerchief.
        fill(ink,{{-34,41},{-39,34},{-39,24},{-32,12},{-14,6},{18,1},{39,17},{43,28},{39,42},{44,55},{29,51},{23,60},{17,50},{6,52},{-1,41},{-3,26},{-12,21},{-20,27},{-28,27},{-23,20},{-32,24}});
        fill(shadow,{{-35,29},{-36,20},{-15,11},{7,6},{30,13},{39,26},{34,37},{36,49},{29,45},{24,50},{7,47},{3,27},{-8,19},{-18,23},{-22,21}});
        fill(ginger,{{-34,23},{-31,15},{-16,9},{3,12},{22,18},{31,37},{33,40},{21,37},{15,30},{12,46},{5,41},{5,28},{-8,17},{-12,18},{-23,23},{-21,18}});
        pen(copper,{{-35,29},{-32,20},{-21,17},{-18,12}},3);
        pen(copper,{{-15,12},{-4,15},{7,23},{12,32}},2);
        pen(copper,{{-6,13},{12,20},{17,27}},2);
        pen(roll,{{-35,20},{-29,16},{-26,15}},2);
        pen(ginger,{{-8,19},{-6,27},{-1,35},{-4,43},{-2,46}},3);
        seg(-5,28,-3,32,copper);
        oval(13,49,6,8,ear);oval(12,47,5,7,dough);
        pen(heat,{{10,46},{11,43},{15,45},{12,49}},2);
        oval(13,55,3,3,shadow);oval(13,54,2,2,roll);p(12,53,flour);
        pen(ink,{{21,44},{24,51},{20,59},{22,62}},2);
        fill(ink,{{-42,22},{-45,11},{-33,3},{-19,-6},{3,-11},{18,-10},{31,-5},{42,3},{48,14},{47,30},{40,42},{30,36},{20,23},{-4,15},{-24,15}});
        fill(0xad6958,{{-42,18},{-38,9},{-25,1},{-18,-5},{5,-9},{25,-5},{40,6},{45,15},{46,28},{39,39},{28,31},{21,18},{-9,11},{-27,13}});
        fill(linen,{{-41,16},{-33,7},{-21,0},{0,-6},{24,-4},{36,6},{21,3},{16,7},{35,12},{38,24},{22,16},{3,10},{-22,10}});
        pen(flour,{{-42,18},{-36,7},{-19,-3},{5,-8},{15,-7}},3);
        fill(flour,{{-29,7},{-17,3},{-6,1},{-16,6}});
        pen(roll,{{-41,21},{-25,13},{-7,11},{11,16},{26,24},{31,32}},3);
        pen(0xb06c5b,{{-16,6},{-5,3},{4,5},{-9,8}});
        pen(0x83414a,{{26,14},{37,27},{39,32}});
        for(int i=0;i<5;i++)seg(2+i*4,11+i*2,4+i*4,9+i*2,ribbon,1);
        p(-31,6,flour);b(-29,7,3,1,roll);
        x=oldX;y=oldY;
    }
};

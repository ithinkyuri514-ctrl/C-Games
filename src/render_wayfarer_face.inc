    void head()const{
        bool ghost=form==Body::Revenant;
        bool stone=form==Body::Basalt,drake=form==Body::Drake;
        bool leaf=form==Body::Rowan;
        int blink=acting::blink(t,.31f);
        bool shut=stun>.69f||(!blade&&!dash&&blink==2);
        C face=stone?0x696179:leaf?0xb87648:drake?0xbd6042:flesh;
        C cheek=stone?0x3b374e:leaf?0x744335:drake?0x813448:clay;
        C temple=stone?0xe09155:leaf?0xdfab65:light;
        C curls=ghost?0x4e5b7a:shade?0x274059:0x272139;
        C gray=ghost?glass:shade?0xaedbdf:0xd3b7a1;
        // A broken wave of hair over the temple and the pale streak left
        // by the blast. Leave the upper lid visible at a one-pixel scale.
        int wind=run?-2:acting::px(1.2f*std::sin(3*t)-2*vertical-stun);
        fill(ink,{{-8,-24},{-10,-31},{-9,-34},{-12+wind,-37},{-8,-37},{-9,-41},
                  {-4,-40},{-2,-43},{2,-42},{7,-43},{6,-40},{11,-38},{8,-35},
                  {9,-31},{11,-29},{8,-28},{8,-25},{5,-23},{0,-23},{-3,-24}});
        fill(cheek,{{-3,-34},{4,-38},{7,-36},{7,-31},{9,-29},{7,-29},{7,-26},
                    {4,-24},{-2,-26},{-4,-30}});
        fill(face,{{-1,-32},{2,-36},{6,-37},{7,-33},{6,-31},{9,-29},{6,-29},
                   {7,-26},{3,-26},{1,-28}});
        pen(temple,{{4,-36},{6,-36},{6,-34}});
        b(7,-31,1,3,temple);p(8,-30,temple);
        int brow=acting::px(drive+casting+stun);
        seg(2,-34-brow,6,-34+brow,bark);b(4,-33,2,1,ash);
        if(shut)b(3,-31,4,1,seal);
        else{
            int gaze=int(vertical>.61f)-int(vertical<-.36f);
            int eye=5-int(injured&&!blade)-int(!game&&std::sin(t*.8f)>.7f);
            b(3,-32,4,3,light);b(eye-1,-33+gaze,3,3,ink);
            p(eye,-31+gaze,ghost?glass:0x924443);p(eye+1,-32+gaze,White);
            seg(2,-32,6,-33+int(blade),ink);
            if(blink==1&&!blade)seg(3,-31,6,-31,ink);
            if(ghost||drake)p(5,-31,fire());
        }
        p(1,-31,temple);p(2,-30,cheek);p(3,-29,cheek);
        if(stun>.4f||drive>.73f||casting>.72f){
            b(4,-28,4,2,ink);b(5,-28,2,1,chalk);p(5,-27,silk);
        }else{
            b(5,-28,2,1,bark);b(5,-27,2,1,temple);
            if(injured&&std::sin(5.23f*t)>.4f)p(4,-27,ink);
        }
        // Rough jaw and the nick in the eyebrow.
        pen(0x422237,{{-2,-32},{-2,-29},{1,-26},{6,-25},{7,-26}});
        b(-1,-28,2,3,bark);b(0,-26,4,2,ash);
        p(1,-27,cheek);p(3,-26,cheek);p(4,-26,0x81504b);p(5,-34,face);
        oval(-3,-30,2,2,cheek);b(-4,-31,3,1,face);p(-2,-31,temple);
        fill(curls,{{-8,-28},{-9,-33},{-7,-36},{-10+wind,-37},{-6,-38},{-7,-40},
                    {-3,-39},{0,-42},{3,-41},{6,-42},{4,-39},{9,-38},{7,-36},
                    {3,-38},{-1,-34},{0,-31},{-4,-33},{-5,-29},{-6,-26}});
        pen(shade?lagoon:0x9a5752,{{-8,-37},{-6,-38},{-5,-37},{-3,-40},{1,-42},{4,-41}});
        pen(ash,{{-9,-34},{-5,-36},{-3,-37},{1,-40}},2);
        pen(0x756274,{{-7,-34},{-6,-36},{0,-38},{3,-41}},2);
        pen(gray,{{-8,-35},{-4,-38},{0,-38},{3,-41}},2);
        b(-5,-37,2,1,shade?glass:chalk);p(0,-39,shade?glass:chalk);
        pen(ink,{{2,-39},{1,-37},{1,-33}});
        p(-5,-29,gray);p(-7,-31,gray);
        b(-8,-32,1,3,shade?lagoon:0xb36955);
        p(-7,-27,brass);p(-2,-28,gold);
        if(ghost||shade){
            for(int k=0;k<4;k++)p(-4-k,-31+2*k,glass);
            gleam(5,-31,9,glass,.16f);
        }
    }
    void scarf(bool clasp)const{
        C flash=shade?0xfa829a:0xff7343;
        if(!clasp){
            if(bell)return;
            for(int j=0;j<2;j++){
                int length=j?(run?32:26):(run?19:15);
                int prev=-25;
                for(int i=0;i<length;i++){
                    float q=i/float(length);
                    int h=-25+int(q*((j?(run?-2:3):9)+(dash?-4:0)+4*std::sin(i*.29f-t*6.1f+j*2.f)));
                    if(water)h-=int(q*4);
                    int a=-3-i;
                    int span=std::max(1,6-4*i/length);
                    if(i>length-4)span=std::max(1,span-1);
                    seg(a+1,prev-1,a,h-1,ink);
                    b(a,h-1,1,span+2,ink);b(a,h,1,span,j?silk:seal);
                    p(a,h,j?flash:silk);
                    if(i%9==5)p(a,h+1,j?0xffb36b:brass);
                    if(i==length-4||i==length-6)b(a,h,1,span,shade?0xf286a6:brass);
                    prev=h;
                }
            }
            return;
        }
        fill(seal,{{-9,-27},{-2,-25},{6,-25},{8,-23},{3,-19},{-7,-22}});
        pen(silk,{{-9,-26},{-6,-25},{1,-23},{6,-24}},3);
        pen(flash,{{-9,-27},{-5,-25},{1,-24},{6,-25}});
        b(-11,-26,4,4,seal);b(-10,-26,2,2,silk);p(-9,-25,brass);
        b(-3,-22,4,1,0xe1493f);
        if(!launch){
            // The curled fish sits in the clasp and comes off when it
            // is finally given to Apricot. One bent wire, two scales.
            b(1,-23,6,4,ink);p(0,-21,ink);
            pen(brass,{{1,-21},{3,-22},{6,-21},{7,-23},{8,-22}});
            b(2,-21,4,2,shade?lagoon:brass);
            b(2,-22,3,1,fire());p(2,-21,ink);p(4,-21,fire());
            p(7,-20,fire());p(8,-23,fire());
            if(game&&game->save.bosses[0]&&!returned)gleam(4,-21,8,fire(),.19f);
        }else{
            b(2,-23,5,3,0xb88960);
            b(2,-22,4,1,chalk);p(4,-22,ink);
        }
        if(returned)for(int k=0;k<4;k++)p(-8+k,-19+(k%2),chalk);
    }

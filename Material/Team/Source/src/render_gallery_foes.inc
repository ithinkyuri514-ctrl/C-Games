    if(k==Railjaw){
        int v=9+breath-(coil?3:0),u=lean;
        for(int d=-1;d<=1;d++){
            int x0=d*7;
            leg(x0,v,x0-4+step,6,x0-8-step,1);
            leg(x0+3,v,x0+9-step,5,x0+11+step,0);
        }
        a.bead(u,v,14,7,coal);a.bead(u,v+1,13,6,low);
        for(int j=-11;j<=8;j+=5){
            a.bead(u+j,v+4,4,5,coal);a.bead(u+j,v+5,3,4,mid);
            a.patch(u+j-1,v+7,3,1,bright);a.pin(u+j,v+4,Gold);
        }
        int x0=u+7,h=v+6;float spin=t*(firing?14.f:coil?7.f:2.f);
        for(int i=0;i<13;i++){
            float ph=spin+i*.48332f;
            int dx=int(std::cos(ph)*9),dy=int(std::sin(ph)*9);
            thorn(x0,h,x0+dx,h+dy,mid);
            a.thread(x0+dx,h+dy,x0+int(std::cos(ph+.18f)*11),h+int(std::sin(ph+.18f)*11),shine);
        }
        a.bead(x0,h,7,7,coal);a.bead(x0,h,6,6,mid);
        for(int i=0;i<4;i++){
            float ph=spin+i*1.57f;a.thread(x0,h,x0+int(std::cos(ph)*6),h+int(std::sin(ph)*6),low);
        }
        a.bead(x0,h,3,3,coal);a.bead(x0,h,2,2,bright);a.pin(x0,h,White);
        a.bead(u+9,v,6,4,coal);a.patch(u+10,v,4,2,coil?White:eye);
        thorn(u+10,v-2,u+18,v-7,bright);thorn(u+11,v-2,u+19,v-1,shine);
        if(firing)for(int i=0;i<5;i++)a.pin(-17-i*2,(i*5+int(t*36))%11,Gold);
    }else if(k==Rivet){
        int v=16+breath-(coil?3:0);
        for(int i=-2;i<=2;i++){
            int u=2*i;
            a.thread(u,v,u*2+int(std::sin(i+t*3)*3),1,i%2?low:mid);
            a.pin(u*2,2,bright);
        }
        for(int d:{-1,1}){
            int h=coil?24:14+step*d;
            leg(0,v,d*8,h-6,d*12,h);
            for(int j=0;j<3;j++)thorn(d*11,h,d*(10+j*2),h+6-j,shine);
            a.patch(d*11-1,h-7,3,10,bright);a.patch(d*11-3,h+2,7,2,shine);
        }
        a.bead(lean,v,7,9,coal);a.bead(lean,v+2,6,7,mid);a.patch(lean-4,v+3,10,2,coal);
        a.patch(lean-1,v+3,2,2,Teal);a.pin(lean+4,v+3,White);
        a.patch(lean-2,v+6,5,9,bright);a.patch(lean-6,v+14,13,3,mid);
        a.patch(lean-4,v+16,9,1,shine);a.patch(lean-3,v-4,7,2,bright);
        for(int i=0;i<3;i++)a.pin(lean+2*i-2,v-2,shine);
    }else if(k==Kite||k==Shroud){
        int u=lean,v=12+breath,span=coil?10:18;
        for(int d:{-1,1}){
            int tip=(k==Kite?18:12)+int(std::sin(t*(k==Kite?10:6)+d*.22f)*(coil?3:8));
            for(int i=0;i<=span;i++){
                int h=v+int(std::sin(i*3.14f/span)*7)+(tip-v)*i/span;
                int h0=h-(k==Kite?(span-i)/2+5-i%3:12-i/3+int(4*std::sin(i*.29f)));
                a.thread(d*i,h,d*i,h0,i%3?mid:low);
                a.pin(d*i,h,bright);a.pin(d*i,h0,shine);
                if(i%4==3)thorn(i*d,h0,(i+5)*d,h0-(k==Shroud?9:4),mid);
            }
            if(k==Shroud){
                a.bead(d*9,tip+3,4,5,coal);a.bead(d*9,tip+3,3,4,bright);
                a.patch(d*9-2,tip+3,5,1,mid);a.patch(d*9,tip,1,7,mid);
                a.pin(d*8,tip+5,White);
                thorn(0,v+5,8*d,v+16,bright);
                a.thread(2*d,v-3,(6+step)*d,v-13,bright);
            }else{
                thorn(-2,v-3,-11-d*3,v-10,bright);
                thorn(d*2,v-2,d*4,v-8,Gold);
            }
        }
        a.bead(u,v,5,7,coal);a.bead(u,v+1,4,6,mid);
        if(k==Kite){
            a.bead(u+3,v+3,5,4,bright);a.patch(u+4,v+3,4,1,coal);a.pin(u+6,v+3,White);
            a.patch(u+6,v,10,3,0xc47b36);a.patch(u+9,v+1,8,1,Gold);
            a.patch(u+15,v-1,2,5,bright);a.pin(u+11,v+1,coal);
        }else{
            a.patch(u-1,v-4,3,9,bright);
            for(int i=-4;i<4;i+=3)a.patch(u-2,v+i,5,1,mid);
            a.bead(u,v+5,4,3,coal);a.pin(u+2,v+6,White);a.pin(u-2,v+6,Teal);
        }

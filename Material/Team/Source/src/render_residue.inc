    // Residue on the verso. The replay is an action or a trace, never the
    // living body of an owner. Specific samples follow recurring testimony.
    void paw(int a,int b,int n){
        o(a,b,n,n-1,brass);
        for(int d:{-3,-1,1,3})p(a+d,b+n+(std::abs(d)==1?2:0),salt);
    }
    void answer(int a,int b,int count){
        for(int i=0;i<count;i++){
            C c=(int(time*2)%(count+1)==i)?salt:steel;
            l(a+i*4,b-3,a+i*4+2,b,c);l(a+i*4+2,b,a+i*4,b+3,c);
        }
    }
    void river(int b){
        for(int j=0;j<3;j++)for(int k=-2;k<=2;k++){
            int a=k*10+int(3*std::sin(j+k+time*2));
            q(a-2,b+j*3,5+j,1,j==1?steel:brass);p(a+3+j,b+j*3+1,salt);
        }
    }
    void dart(int a,int b,int d){
        o(a,b,3,2,silk);p(a+d,b+1,salt);l(a,b-2,a-5*d,b-4,patina);
        for(int k=1;k<=5;k++){
            int n=b+int(1.2f*k*std::sin(time*3.f));
            l(a-k*d,b+1,a-k*d,n,paper);p(a-k*d,n,glint);
        }
        p(a+d*4,b,brass);
    }
    void lightWire(int a,int b,int u,int v){
        l(a,b,u,v,red);int n=std::max(1,std::max(std::abs(u-a),std::abs(v-b)));
        int pos=int(std::fmod(time*8.f,float(n)));
        for(int k=0;k<n;k+=4)p(a+(u-a)*k/n,b+(v-b)*k/n,glint);
        jewel(a+(u-a)*pos/n,b+(v-b)*pos/n,salt);
    }
    void reveal(){
        switch(page){
        case 0:break; // Witness strip already gains two bright peaks.
        case 1:lightWire(-16,13,8,-11);answer(9,-9,2);break;
        case 2:answer(14,-3,3);q(-3,-14,7,1,red);break;
        case 3:river(-13);l(-15,-9,0,-9,salt);break;
        case 4:l(1,-6,1,-12,salt);l(-2,-9,1,-12,salt);l(4,-9,1,-12,salt);break;
        case 5:edge(-24,-11,17,12,paper,salt);textRows(-22,-2,12,3,ink);nut(-12,-9);break;
        case 6:edge(-6,-16,27,14,oak,brass);q(-4,-10,21,2,patina);nut(-3,-5);break;
        case 7:break;
        case 8:jewel(2,-2,red);l(17,-12,24,2,flax);o(24,3,2,4,brass);break;
        case 9:lightWire(4,12,8,-12);break;
        case 10:case 12:case 16:case 17:case 19:
            river(-15);if(page==16)answer(15,8,2);
            if(page==19)toothwheel(0,1,5,7,time*.5f);
            if(page==17)lightWire(5,-10,19,10);
            break;
        case 11:for(int k=0;k<6;k++)nut(-20+k*8,-10);break;
        case 13:case 21:case 22:case 27:case 29:case 30:
            tendril(-19,-14,26,2,steel);tendril(20,-14,19,-1,flax);
            for(int j=0;j<6;j++){
                int a=-17+j*7,h=15-int(std::fmod(8*time+11*j,26.f));
                l(a,h,a+1,h+1,salt);
            }
            break;
        case 14:case 15:answer(15,9,2);river(-15);break;
        case 18:for(int i=0;i<7;i++){q(-19,-9+i*3,16,1,red);o(11,-9+i*3,1,1,salt);}break;
        case 20:for(int i=0;i<5;i++){q(1,8-i*3,12,1,red);p(i+2,8-i*3,salt);}break;
        case 23:answer(7,1,3);break;
        case 24:lightWire(15,-11,15,10);break;
        case 25:case 33:case 36:case 38:case 57:case 94:case 107:
            stamp(17,7);stamp(-16,2);
            lightWire(-14,3,15,9);break;
        case 26:q(-20,-14,20,1,glint);answer(11,11,3);break;
        case 28:case 31:case 37:case 39:
            edge(5,-14,18,14,ink,brass);sign(14,-7,page==31?"三":"北",page==31?"3":"N",salt);break;
        case 32:lightWire(-15,6,14,-11);q(1,-4,2,4,red);break;
        case 34:q(-20,-8,18,18,ink);sign(-11,1,"检","FIX",salt);break;
        case 35:circleRim(-11,-4,6,6,brass,ink);p(-11,0,red);nut(-11,-4);break;
        case 40:case 44:case 49:case 50:case 53:case 54:
            answer(14,9,3);answer(-23,-10,2);break;
        case 41:lightWire(9,-8,26,-6);p(-6,-10,salt);p(-3,-13,brass);break;
        case 42:for(int j=0;j<5;j++)o(9+j%2*4,8+j/2*3,2,2,silk);nut(11,11);break;
        case 43:tendril(2,0,16,1,steel);break;
        case 45:q(-26,-4,10,12,paper);l(-25,3,-17,3,steel);q(-24,-1,6,3,ink);break;
        case 46:case 63:case 64:case 111:
            for(int j=0;j<3;j++)jewel(-19+6*j,10-j%2*3,j==int(time*2)%3?salt:brass);
            lightWire(-17,9,21,-3);break;
        case 47:case 55:case 56:case 59:
            lightWire(-21,-11,-6,5);lightWire(-6,5,23,11);break;
        case 48:q(-15,-3,19,15,ink);sign(-6,4,"准","GO",red);break;
        case 51:river(-15);break;
        case 52:o(1,9,17,2,steel);q(-5,10,9,1,salt);answer(12,8,2);break;
        case 58:case 60:case 61:case 65:case 67:case 68:
            dart(17,8,-1);lightWire(-20,-13,13,6);break;
        case 62:for(int j=-1;j<=1;j++)nut(j*11,j*8);break;
        case 66:edge(-16,-11,32,8,dark,brass);textRows(-14,-6,26,2,steel);break;
        case 69:nut(8,-5);l(1,-4,7,-2,salt);break;
        case 70:case 71:case 72:case 74:case 75:
            for(int i=0;i<7;i++){
                int a=-19+i*6;int h=-10+(i+1)%2*3;
                o(a,h,2,2,brass);l(a,h,a+1,h+3,salt);
            }
            break;
        case 73:break;
        case 76:case 77:case 78:case 79:lightWire(-17,-4,18,-10);break;
        case 80:case 81:case 82:case 83:case 84:case 85:case 87:case 88:case 89:
            paw(16,4,3);paw(-15,-10,2);
            if(page==87)jewel(17,-8,glint);
            if(page==88)l(0,-4,-10,-9,red);
            break;
        case 86:answer(-26,9,2);answer(13,-10,2);break;
        case 90:case 91:case 92:case 93:case 95:case 97:case 98:case 99:
            river(-14);if(page==95){o(-1,-3,2,2,coal);o(-4,-8,2,1,paper);}
            if(page==98)answer(12,4,2);
            break;
        case 96:case 114:
            q(-21,-10,20,1,brass);jewel(-15,-10,salt);break;
        case 100:case 103:case 105:case 109:
            nut(14,8);nut(-20,-11);lightWire(14,8,-20,-11);break;
        case 101:case 102:river(-14);dart(-16,10,1);break;
        case 104:case 106:case 108:case 110:case 112:case 113:
            lightWire(-20,-13,-6,-7);lightWire(-6,-7,16,-12);
            for(int i=0;i<3;i++)p(-4+i*2,-6,red);
            break;
        case 115:answer(-23,10,2);q(12,6,5,1,salt);break;
        case 116:for(int j=0;j<12;j++)p(11-j*2,j*2-10,salt);break;
        case 117:l(7,13,7,2,red);l(7,2,5,6,red);l(7,2,9,6,red);break;
        case 118:for(int j=0;j<7;j++)p(-12+4*j,-7,red);break;
        case 119:o(-9,-9,9,4,patina);o(-9,-7,9,2,glint);o(-9,-7,7,1,ink);break;
        }
    }

    // Paired pylons built into the bedrock, with a single continuous,
    // translucent seam exactly as wide as the two sealed columns. The
    // watchtowers and their chimes remain after the oath is released.
    void border(int col,TileKind kind){
        int x=(col+1)*16-cx,y=28*16-cy;
        if(x<-132||x>ScreenW+132||y<0)return;
        bool locked=game.tileSolid(kind,game.spirit);
        int n=kind==TileKind::WardenGate?0:kind==TileKind::ChoirGate?1:2;
        palette(n==0?S::Belfry:n==1?S::Cathedral:S::Fortress);
        C seal=locked?(n==0?0xffb877:n==1?0xb9abff:0xe78c84):0x91d7b0;
        C dusk=mix(slate,Ink,.36f);
        for(int d:{-1,1}){
            int a=x+d*40,span=19;
            int h=133+n*13+(d<0?27:2);
            turret(a,y,span,h,col+(d>0),false);
            box(a-span-1,y-14,2*span+3,14,dusk);
            timber(a-span-2,y-18,2*span+5,5,slate);
            banner(a,y-h+16,32+n*4,8);
            window(a,y-73,42,12,1+n%2);
            lantern(a-d*16,y-69,24,.75f);
            // Flying buttress and chiseled ribs at the base of the arch.
            for(int i=0;i<25;i++){
                int w=int(24-std::sqrt(576.-(24-i)*(24-i)));
                int b=a+d*16;
                box(d>0?b:b-w,y-4-i,w+1,1,mix(slate,0x141821,.35f));
                px(b+d*w,y-4-i,trim);
            }
            plants(a+12*d,y-4,14+(col%9),col+4*d);
        }
        for(int i=-27;i<=27;i++){
            int h=int(23*std::sqrt(std::max(0.f,1.f-i*i/729.f)));
            int u=x+i;
            box(u,y-122,1,51-h,dusk);
            box(u,y-80-h,1,10,i%5?slate:trim);
            px(u,y-70-h,brass);
        }
        timber(x-28,y-123,57,7,slate);
        spire(x,y-123,31,55+n*9,2,n==1);
        vane(x,y-176-n*9,21,loom,n==0);
        if(n==0)bell(x,y-102,20);
        else for(int d:{-1,1})lantern(x+d*12,y-99,13+n*4);
        int z=y-116;
        dot(x,z,18,Ink);dot(x,z,17,brass);dot(x,z,16,dusk);
        for(int j=0;j<12;j++){
            float t=j*.523599f;
            ln(x+int(8*std::cos(t)),z+int(8*std::sin(t)),x+int(15*std::cos(t)),z+int(15*std::sin(t)),trim);
            dot(x+int(12*std::cos(t)),z+int(12*std::sin(t)),1,j%3?brass:seal);
        }
        diamond(r,x,z,8,brass);diamond(r,x,z,6,Ink);diamond(r,x,z,4,seal);
        halo(x,z,31,seal,.23f);
        if(locked){
            for(int j=0;j<y;j++){
                int h=y-j;
                if(j>ScreenH||(h>=72&&h<148+n*5))continue;
                float strength=h<72?.4f:.20f;
                float phase=game.time*1.4f+j*.048f;
                r.blend(x-16,j,32,1,mix(seal,Ink,.56f),strength);
                for(int d:{-1,1}){
                    int a=x+d*15;
                    px(a,j,mix(seal,Ink,.34f+.19f*std::sin(phase)));
                    int b=x+int(d*12*std::cos(phase));
                    px(b,j,mix(seal,Ink,.38f));
                    if((j+cy)%41==1)diamond(r,b,j,2,seal);
                }
            }
            for(int d:{-1,1}){
                for(int i=0;i<3;i++)ln(x+d*18+i-1,y-75,x-d*18+i-1,y-11,i==2?brass:dusk);
                for(int i=0;i<=10;i++){
                    int u=x+d*(18-i*36/10),v=y-75+i*64/10;
                    diamond(r,u,v,3,trim);diamond(r,u,v,2,Ink);
                }
            }
            dot(x,y-42,12,Ink);dot(x,y-42,10,brass);dot(x,y-42,9,dusk);
            diamond(r,x,y-42,7,seal);diamond(r,x,y-42,5,dusk);box(x-1,y-45,3,7,seal);
            halo(x,y-42,43,seal,.32f);
        }else{
            for(int d:{-1,1})chain(x+d*17,y-73,11);
            for(int k=0;k<9;k++){
                int h=(int(game.time*15)+k*19)%61;
                px(x+int(16*std::cos(k*8.f+game.time+h*.067f)),y-h,mix(seal,Ink,h/88.f));
            }
        }
    }

    // The new timber stands at road level. Across the Veil, sound
    // carries the earlier span three tiles higher. Both are drop-through.
    void rebuilt(int n){
        if(!wake::unlocked(game.save.funerals,n))return;
        int x=(wake::doorstep(n)+2)*Tile-cx;
        bool echo=game.spirit;
        int y=wake::bridgeLevel(echo)*Tile-cy;
        if(x<-92||x>ScreenW+92||y<-60||y>ScreenH+116)return;
        float t=game.reducedMotion?0.f:game.time;
        palette(n==0?S::Inn:n==1?S::Cathedral:S::Fortress);
        C c=echo?0x87f9ea:n==2?0xc7dded:n?0xffbc77:0xf4c467;
        if(echo){
            for(int j=-32;j<32;j++){
                int h=int(2+std::sqrt(float(1024-j*j))*.3f*(1+.48f*std::sin(t*2+j*.37f)));
                for(int k=1;k<h;k++)px(x+j,y+k,mix(0x253661,0x61c9c2,1.f-k/float(h)));
                px(x+j,y,c);
                if(j%6==0){
                    int l=13+int(5*std::cos(j*.5f+t));
                    ln(x+j,y+5,x+j,y+l,0x447385);
                    diamond(r,x+j,y+l,2,j%4?Teal:Violet);
                }
            }
            for(int d:{-1,1}){
                int u=x+d*29;
                for(int j=0;j<51;j++){
                    int b=u+d*int(5*std::sin(j*.13f+t));
                    px(b,y+48-j,j%7?0x47748a:Teal);
                    if(j%9==0)diamond(r,b,y+48-j,1,White);
                }
                halo(u,y,24,c,.24f);diamond(r,u,y,4,c);diamond(r,u,y,2,White);
            }
            for(int k=0;k<15;k++){
                int u=x+int(hash(k,n)%57)-28,h=(k*17+int(t*13))%35;
                px(u,y-1-h,mix(c,0x355975,h/37.f));
                if(n==1&&k%4==0){ln(u,y-h,u,y-h-5,Violet);box(u-2,y-h,3,2,c);}
            }
            halo(x,y,44,c,.15f);
        }else{
            for(int d:{-1,1}){
                int u=x+28*d;
                timber(u-3,y-23,6,49,plank);
                ln(u,y+25,x,y+4,Ink);ln(u,y+24,x,y+3,trim);
                ln(u,y+23,x,y+2,brass);
                ln(u+1,y-19,u+1,y+23,trim);
                lantern(u,y-23,8,.63f);
                for(int j:{10,20}){
                    int k=x+d*j;
                    ln(k,y-12,k,y+5,slate);ln(k+1,y-12,k+1,y+5,trim);
                    ln(k-d*8,y-10,k,y-2,brass);
                }
            }
            timber(x-31,y-13,63,3,plank);
            for(int j=0;j<8;j++){
                int u=x+j*8-32;
                box(u,y,8,8,Ink);box(u+1,y,7,5,j%2?slate:tile);
                ln(u,y,u+7,y,c);ln(u+2,y+2,u+6,y+2,trim);px(u+4,y+5,brass);
                if(n==1){box(u+1,y+5,4,4+(j%4)*2,brass);box(u+2,y+5,2,4+(j%4)*2,c);}
                if(n==2){ln(u+1,y+1,u+4,y+1,White);px(u+3,y+2,0x9ba4ba);}
            }
            dot(x,y-12,6,brass);dot(x,y-12,4,tile);diamond(r,x,y-12,2,c);
        }
    }

    #include "render_quay_clock.inc"
    #include "render_quay_falcon.inc"
    #include "render_quay_nave.inc"
    #include "render_quay_stack.inc"
    #include "render_quay_keep.inc"
    #include "render_quay_garden.inc"
    void local(){
        // Angled braces and a service line tie the end of the high road
        // into the outlying dock. The frame is open between floors.
        if(k==6){
            int x0=street(1050);
            plank(x0,gy(18),x0-32,gy(21),5);
            plank(x0-32,gy(21),x0+26,gy(24),5);
            plank(x0+26,gy(24),x0,gy(27),5);
        }
    }
    void finish(){
        for(const auto& site:g.room().buildings){
            if(site.buried||site.x/80!=k)continue;
            int u=site.x*Tile+site.width*8-cx;
            int v=gy(site.floor-6*site.levels);
            if(!on(u,196)||v>r.height+226||v<-420)continue;
            switch(site.x){
                case 29:tideClock(u,v);break;
                case 103:aerie(u,v);break;
                case 189:planet(u,v);break;
                case 258:case 299:campanile(u,v,site.x==258);break;
                case 265:windowShip(u,v);break;
                case 343:case 373:casting(u,v,site.width*8,site.x==343);break;
                case 423:case 460:lastKeep(u,v,site.x==460);break;
                case 509:nursery(u,v);break;
            }
        }
        if(k==6){
            band(street(1056),gy(18),32,gleamEdge);
            band(street(1016),gy(21),24,gleamEdge);
            band(street(1064),gy(24),24,gleamEdge);
        }
    }

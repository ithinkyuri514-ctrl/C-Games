void crownGrate(){
    Game g;g.newGame();
    for(int i=0;i<3;i++)for(bool night:{false,true}){
        g.save.bosses={i>=1,i>=2,false};
        int off=(i-2)*160;
        g.spirit=night;
        g.enterRoom(0,float((467+off)*16+8),28*16);g.enemies.clear();
        for(int k=0;k<65;k++){
            Input i;i.right=true;
            g.update(tick,i);
            CHECK(!g.blocked(g.player.rect())&&g.player.y<=449);
        }
        CHECK(g.player.x>=(472+off)*Tile);
        g.enterRoom(0,float((470+off)*16+8),448);g.enemies.clear();g.update(tick,{});
        CHECK(g.player.grounded);
        Input drop;drop.down=drop.jumpPressed=true;g.update(tick,drop);
        for(int k=0;k<24;k++)g.update(tick,{});
        CHECK(g.player.y>448);
        g.enterRoom(0,float((458+off)*16+8),672);g.enemies.clear();
        int steps=0;
        while(g.player.y>448&&steps++<178){
            Input i;i.up=true;g.update(tick,i);
            if(g.blocked(g.player.rect())||!g.player.grounded){
                std::cerr<<"Unusable crown ladder "<<g.player.x<<" "<<g.player.y<<"\n";CHECK(false);
            }
        }
        CHECK(g.player.y==448&&std::abs(g.player.x-((470+off)*Tile+8))<=1);
    }
    std::cout<<"PASS all three storm drains in both planes, walk right, descend and climb all 224px\n";
}

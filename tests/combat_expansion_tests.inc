// Focused fixtures verify move sets and economy; not human combat balance evidence.
void combatExpansionChecks(){
 for(int kind=10;kind<=12;kind++)for(bool enraged:{false,true}){
  auto g=fresh();unitArena(g,1,520,352);g.player.invuln=999;Enemy boss=target(680,352);boss.kind=kind;boss.hp=enraged?400:1000;boss.maxHp=1000;boss.attackCd=0;g.enemies={boss};std::set<int> patterns;bool windup=false,recovery=false,moved=false;
  for(int frame=0;frame<1500;frame++){
   // Keep the immortal target within activation range so all patterns can cycle.
   g.player.x=std::clamp(g.enemies[0].x-150.f,30.f,1200.f);g.player.y=352;g.dt=Step;g.time+=Step;g.frameCount++;g.updateEnemies();
   const auto&e=g.enemies[0];check(std::isfinite(e.x)&&std::isfinite(e.y),"Boss movement became nonfinite");
   windup|=e.phase==1&&e.telegraph>0;recovery|=e.phase==3;moved|=std::abs(e.x-680)>12||e.y<330;if(e.phase==2)patterns.insert(e.attackPattern);g.projectiles.clear();
  }
  check(patterns.size()==6&&windup&&recovery&&moved,"Boss did not show six attacks, windup, movement and recovery");check(g.enemies[0].enraged==enraged,"Boss half-health phase transition incorrect");
 }
 std::set<int> cooldowns;
 for(int weapon=0;weapon<6;weapon++){
  auto g=fresh();unitArena(g,1,500,352);g.player.weapon=Weapon(weapon);g.enemies={target(weapon==4?620:527,352)};Input attack;attack.attackPressed=true;tick(g,attack);cooldowns.insert(int(g.player.attackCd*1000));
  check(g.enemies[0].hp<1000||!g.projectiles.empty(),"Weapon produced neither damage nor projectile");
  if(weapon==3)check(g.enemies[0].status==2,"Hammer did not stagger");
  if(weapon==4)check(!g.projectiles.empty()&&g.projectiles[0].element==-1,"Bow did not fire a physical arrow");
  if(weapon==5){g.enemies={target(590,352)};g.player.attackCd=0;tick(g,attack);check(g.enemies[0].hp<1000,"Whip lacks its extended range");}
 }
 check(cooldowns.size()==6,"Weapon timing lost distinct identities");
 for(int soul=0;soul<6;soul++){
  auto g=fresh();unitArena(g,1,500,352);g.player.soul=Soul(soul);g.player.energy=100;Input cast;cast.castPressed=true;tick(g,cast);
  check(g.projectiles.size()==size_t(soul==3?3:1),"Soul projectile pattern incorrect");check(g.projectiles[0].element==soul,"Soul projectile element incorrect");
  if(soul==3){g.enemies={target(545,352)};g.dt=Step;for(int i=0;i<25;i++)g.updateProjectiles();check(g.enemies[0].status==4,"Venom needles did not poison");}
  if(soul==4){g.enemies={target(550,320)};g.player.hp=50;g.dt=Step;for(int i=0;i<90;i++)g.updateProjectiles();check(g.enemies[0].hp<1000&&g.player.hp>50,"Grave spirit failed homing or healing");}
  if(soul==5){g.enemies={target(550,352),target(590,352)};g.dt=Step;for(int i=0;i<90;i++)g.updateProjectiles();check(g.enemies[0].hp<1000&&g.enemies[1].hp<1000,"Void did not burst across nearby enemies");}
 }
 for(int kind=0;kind<=8;kind++){
  auto g=fresh();unitArena(g,1,500,352);g.player.invuln=999;auto e=target(580,kind==7?280:352);e.kind=kind;e.attackCd=0;g.enemies={e};
  tick(g,{},300);check(std::isfinite(g.enemies[0].x)&&std::isfinite(g.enemies[0].y)&&g.projectiles.size()<100,"Enemy archetype invalid or unbounded");
 }
}
void shopPersistenceChecks(){
 auto g=fresh();check(shopCatalog().size()==7,"Merchant catalog incomplete");g.mode=Mode::Shop;g.save.shards=0;
 check(!g.purchase(0)&&!g.save.weapons[3],"Purchase bypassed insufficient funds");g.save.shards=2000;
 check(!g.purchase(5)&&!g.save.souls[5],"Purchase bypassed guardian lock");g.save.bosses.fill(true);
 for(int i=0;i<6;i++){int before=g.save.shards;check(g.purchase(i)&&g.shopOwned(i),"Valid trade failed");check(g.save.shards==before-shopCatalog()[i].price,"Trade price incorrect");before=g.save.shards;check(!g.purchase(i)&&g.save.shards==before,"Owned item charged again");}
 g.player.flasks=1;g.selected=6;int before=g.save.shards;Input buy;buy.enterPressed=true;tick(g,buy);check(g.player.flasks==3&&g.save.shards==before-12,"Refill trade failed");
 Input held;held.interact=true;tick(g,held,90);check(g.mode==Mode::Shop&&g.save.shards==before-12,"Held interaction repeats shop purchase or closes menu");
 g.player.weapon=Weapon::ChainWhip;g.player.soul=Soul::Void;g.save.defeated[222]=true;g.save.trackedQuest=9;g.writeSave();Game loaded;check(loaded.hasSave&&loaded.save.weapon==Weapon::ChainWhip&&loaded.save.soul==Soul::Void&&loaded.save.weapons[5]&&loaded.save.souls[5]&&loaded.save.defeated[222]&&loaded.save.trackedQuest==9,"Version six expansion failed round trip");
 // Construct the actual old field widths (three souls/weapons), not a new save with an old label.
 std::ostringstream payload;payload<<"0 0 128 448 77 2 0 1 42 0 2\n";
 for(int i=0;i<4;i++){payload<<"1 ";}for(int i=0;i<3;i++){payload<<"1 ";}for(int i=0;i<3;i++){payload<<"0 ";}for(int i=0;i<16;i++){payload<<(i==0)<<' ';}for(int i=0;i<64;i++){payload<<(i==12)<<' ';}
 payload<<"\n1 1 \n2 1 1 1 ";for(int i=0;i<24;i++)payload<<(i==1)<<' ';payload<<"0 0 0 0 0 0 0 0 0 \n";
 for(int i=0;i<256;i++){payload<<(i==100)<<' ';}for(int i=0;i<16;i++){payload<<(i==0)<<' ';}payload<<"1 ";auto data=payload.str();uint32_t hash=2166136261u;for(unsigned char c:data){hash^=c;hash*=16777619u;}
 {std::ofstream file(activeDir/"soulforge.sav",std::ios::binary|std::ios::trunc);file<<"SOULFORGE 5 "<<hash<<'\n'<<data;}
 Game old;check(old.hasSave&&old.save.shards==77&&old.save.weapon==Weapon::ThreadSickle&&old.save.soul==Soul::Frost&&old.save.defeated[100]&&!old.save.weapons[3]&&!old.save.souls[3],"Real version five save failed migration");old.continueGame();old.writeSave();Game migrated;check(migrated.hasSave&&migrated.save.shards==77&&migrated.save.defeated[100],"Migrated version five progress failed re-save");
}

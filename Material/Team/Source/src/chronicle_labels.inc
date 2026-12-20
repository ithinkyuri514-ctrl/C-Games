// Gameplay names in both languages use stable enum order. No display text enters a save.
namespace sf::city {
Words siteName(Trial k){
    static constexpr Words values[]={
        {"窗下避难所","Shelter at the Window"},
        {"失声钟楼","The Voiceless Belfry"},
        {"旧城水闸","The Sunken Lock"},
        {"纺魂机房","Spindle Hall"},
        {"禁卫哨所","The Watch"},
        {"断旗高塔","The Broken Standard"},
        {"摆渡人的信","Ferryman's Letter"},
        {"灯下围城","A Lamp Under Siege"},
        {"两份证词","Two Witnesses"},
        {"测星台","The Orrery"},
        {"水银暗室","The Silver Cabinet"},
        {"记忆果园","Memory Orchard"},
        {"无碑墓穴","Unmarked Graves"},
        {"封路猎场","Blocked trail"},
        {"封灯礼堂","The Warded Chapel"},
        {"过不去的路","The way through"},
        {"熄火工坊","Firebreak"},
        {"复声室","Listening post"},
        {"最后的证人","The Last Witness"},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
Words taskName(Task k,int realm){
    if(realm==2&&k==Task::Guest)return {"引渡亡魂","Guide a lost soul"};
    if(realm==2&&k==Task::Hunter)return {"询问猎人的残影","Question the fallen hunter"};
    if(k==Task::Hunter)return {"请猎人辨认兽迹","Ask the tracker"};
    static constexpr Words values[]={
        {"安置幸存者","Shelter a survivor"},
        {"敲响编钟","Ring the chime"},
        {"转动闸轮","Turn the wheel"},
        {"接手机关","Work the mechanism"},
        {"查验哨牌","Check the watch token"},
        {"点亮信标","Light the beacon"},
        {"收取密信","Take the letter"},
        {"追溯残响","Read the echo"},
        {"熄灭火盆","Quench the brazier"},
        {"摘取记忆","Gather the memory"},
        {"提灯照字","Read by lamplight"},
        {"拓下碑文","Take a rubbing"},
        {"调整星轨","Align an orbit"},
        {"保护炉心","Tend the hearth"},
        {"辨认兽迹","Read the tracks"},
        {"取回证物","Recover the evidence"},
        {"商量救援","Plan a rescue"},
        {"解除封印","Break the seal"},
        {"听取证词","Take testimony"},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
Words instruction(Trial k){
    static constexpr Words values[]={
        {"安置两位生者，去灵界引渡一名亡者。","Shelter two survivors and guide a soul in Spirit."},
        {"按西塔、中塔、东塔的次序敲钟。","Ring the west, middle and east bells in order."},
        {"降下水位，在灵界取走回声，再关东闸。","Drain the pool, read the spirit echo and close the east lock."},
        {"取得纺线，修好织机，再点亮阅灯。","Collect the thread, mend the loom and light the reading lamp."},
        {"查验两块哨牌，击败带红印的守军。","Check both tokens and defeat the marked patrol."},
        {"沿楼梯攀上城垛，在两界传递火光。","Climb the battlements. Relay the flame between realms."},
        {"接过密信，核对暗号，交给收信人。","Take the letter, verify its seal and find the recipient."},
        {"保住炉心，击退佩戴红印的袭击者。","Tend the hearth and defeat the marked ambushers."},
        {"取回两界的证物，让证人说完。","Find evidence in each realm, then hear the witness."},
        {"取两界星图，修复中央刻盘。","Trace the orbits and repair the central dial."},
        {"在镜室中找出被偷换的记忆。","Recover the missing memory in the mirror cabinet."},
        {"在两界采种，放回温室的炉心。","Gather seeds in both realms and restore the hearth."},
        {"穿过琥珀墙，拓下三块墓碑。","Cross the amber veil and record three headstones."},
        {"查验猎踪，击败带红印的猎手。","Track and defeat the marked hunter."},
        {"解开礼堂的封灯阵，再取圣印。","Quench the chapel lights and claim the seal."},
        {"找当班的人，决定怎样打通撤离路。","Find the watch and choose how to clear the route."},
        {"熄灭两座火盆，打开通风阀。","Quench both fires and open the vent."},
        {"取回录音，校正潮纹。去灵界找留下它的证人。","Find the recording and match the tide. Seek the witness in Spirit."},
        {"击败守印人，回到庭心解除封印。","Defeat the custodian and unseal the central dais."},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
Words machineName(Machine k){
    static constexpr Words values[]={
        {"铜管回声","Copper Veins"},
        {"逆行星盘","Counterwheel"},
        {"熄灯祈祷","Lights Out"},
        {"潮汐织纹","Roll the Tide"},
        {"折光棱镜","Glass Ray"},
        {"成双的记忆","Kindred Memories"},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
Words machineRule(Machine k){
    static constexpr Words values[]={
        {"旋转管节，让左上角的水流通往每一格。","Rotate the pipes. Feed every cell from the top left."},
        {"大指针顺转一格，左右邻针逆转。对齐每一格的金色刻度。","Turn a hand clockwise. Its neighbours turn back. Match all gold ticks."},
        {"按下一盏灯会翻转它和上下左右四盏灯。熄灭全部灯。","Toggle a lamp and its four neighbours. Put every light out."},
        {"用边缘的箭头移动整行或整列。让大色块与右上角的小印一致。","Use edge arrows to slide rows or columns. Match each corner mark."},
        {"转动斜镜，把左边的光送到右侧金框。空心方格可以透光。","Flip mirrors to reach the gold exit on the right. Clear panes pass light."},
        {"翻开两张相同的符帖。翻错后再选一张即可继续。","Reveal matching pairs. After a miss, choose a card to try again."},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
Words crestName(int k){
    static constexpr Words values[]={
        {"炉前的座位","Hearth Seat"},
        {"剪灯芯","Wick Shears"},
        {"回潮","Undertow"},
        {"渡船铜牌","Ferry token"},
        {"花刺","Briar"},
        {"青药匣","Herbal Case"},
        {"镜尘","Mirror Dust"},
        {"余音","Aftertone"},
        {"行军结","March Knot"},
        {"逆旗","Broken Flag"},
        {"热铆","Hot Rivet"},
        {"灰烬衣","Cinder Coat"},
        {"风眼","Storm Eye"},
        {"双生月","Twin Moons"},
        {"墓中春","Gravespring"},
        {"雾犬牙","Mist Fang"},
        {"汞鱼鳞","Silver Scale"},
        {"铸魂誓","Smith's Oath"},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
Words crestEffect(int k){
    static constexpr Words values[]={
        {"击败敌人恢复 6 点生命。","Defeating a foe restores 6 health."},
        {"对燃烧目标的近战伤害提高 45%。","Deal 45% more melee damage to burning foes."},
        {"水中移动更快，水下受伤减半。","Move faster in water and halve submerged damage."},
        {"击败敌人多得 4 枚魂屑和 8 点魂能。","Gain 4 extra shards and 8 energy per kill."},
        {"受伤时向周围反击 22 点伤害。","Retaliate for 22 damage when hit."},
        {"药瓶额外回复 25 点生命。","Flasks restore 25 additional health."},
        {"切换世界后 2 秒内伤害提高 40%。","Gain 40% damage for 2 seconds after shifting."},
        {"施法消耗降低 30%。","Spells consume 30% less energy."},
        {"冲刺冷却缩短，结束时恢复少量魂能。","Dash sooner. Recover energy on landing a dash."},
        {"生命低于一半时减伤 35%。","Take 35% less damage below half health."},
        {"对护甲和持盾的敌人造成额外伤害。","Strike harder against shields and armour."},
        {"每隔 16 秒可抵消一次伤害。","Block one hit every 16 seconds."},
        {"在空中攻击附带 9 点伤害。","Airborne attacks deal 9 extra damage."},
        {"灵界施法威力提高 40%。","Spells in spirit deal 40% more damage."},
        {"每击败一名精英就补满药瓶。","Refill flasks on defeating a marked foe."},
        {"对生命不足三成的敌人伤害翻倍。","Double damage against foes under 30% health."},
        {"切换世界时短暂无敌。","Briefly evade attacks when changing realm."},
        {"每次命中守印人恢复 2 点生命。","Restore 2 health per hit on a custodian."},
    };
    return values[std::clamp(int(k),0,int(sizeof(values)/sizeof(*values))-1)];
}
}

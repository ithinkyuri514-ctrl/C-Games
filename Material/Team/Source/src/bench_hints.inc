// Q compares the imprint. R is a separate, optional, live nudge. A nudge
// never spends a flask, rotates a part or credits a mandatory observation.
int pathPiece(bool mirror,int order){
    constexpr int water[]={0,3,4,1,2,5},light[]={3,0,1,4,5,2};
    return (mirror?light:water)[order];
}
namespace {
int orientation(bool mirror,int i){
    constexpr int water[]={2,1,2,0,3,0},light[]={0,1,0,0,1,0};
    return (mirror?light:water)[i];
}
}
Hint suggest(const State& s){
    if(!s.examined&&(s.item==Fork||s.item==Cam))return {-1,0};
    switch(s.item){
    case Fork:return {1,1};
    case Winch:return {3,1};
    case Drain:case Mirror:{
        if(flows(s))break;
        bool mirror=s.item==Mirror;
        for(int n=0;n<6;n++){
            int i=pathPiece(mirror,n),mod=mirror?2:4;
            int turns=(orientation(mirror,i)+mod-s.val[i])%mod;
            if(turns)return {i,turns};
        }
        break;}
    case Choir:
        for(int i=0;i<3;i++)if(s.val[i]!=target(i)){
            int delta=(target(i)-s.val[i]+5)%5;
            return {i,delta<=2?delta:delta-5};
        }
        break;
    case Boiler:
        // Work from the end of a surplus run, to avoid pumping into
        // another full tank even if the player has already made many moves.
        for(int i=0;i<3;i++)if(s.val[i]>2&&s.val[(i+1)%3]<=2)return {i,1};
        break;
    case Cam:if(s.sequence<4)return {s.sequence==3?3:pattern(s.sequence),1};break;
    case Roots:
        if(s.val[1])return {1,1};
        for(int i:{0,2})if(!s.val[i])return {i,1};
        break;
    }
    return {-2,0};
}
std::string hintText(const Game&g){
    const auto& s=g.investigation;
    auto h=suggest(s);
    auto t=[&](const char*cn,const char*en){return city::tr(g,cn,en);};
    if(h.index==-1)return t("先按 Q 翻看旧痕。等你看过当年的记录，再拿实物校对。","Press Q first. Inspect the old trace before testing the instrument.");
    if(h.index==-2)return t("已经对齐。按 E 确认。","Everything lines up. Press E to confirm.");
    auto n=std::to_string(h.index+1),d=std::to_string(std::abs(h.change));
    switch(s.item){
    case Fork:return t("选中间的裂叉，按 E。看第二个峰，它比第一个矮了近一半。","Strike the split fork in the middle. The second peak is almost half the first.");
    case Winch:return t("右端是 4 × 3。左端重 3，把它移到第 4 孔，按 E 试放。","The right side is 4 x 3. Place the left weight of 3 at hole 4. Press E.");
    case Drain:case Mirror:{
        std::string part=(h.index<3?t("上排第 ","Top row, column "):t("下排第 ","Bottom row, column "))+std::to_string(h.index%3+1);
        return part+t(" 格，按 E 转 ",". Press E to turn it ")+d+t(" 次。顺着亮起来的路往前找。"," time(s). Follow the lit path.");}
    case Choir:return t("第 ","Track ")+n+(h.change<0?t(" 轨。按 W 上移 ",". W moves up. Press "):t(" 轨。按 S 下移 ",". S moves down. Press "))+d+
        t(" 格。三轨都对好再按 E。"," time(s). E plays all three.");
    case Boiler:return t("选第 ","Choose valve ")+n+t(" 个阀，按一次 E。送一格到第 ",". E sends one unit to tank ")+std::to_string((h.index+1)%3+1)+t(" 个缸。",".");
    case Cam:return s.sequence==3?t("最后一格选右边的虚线。按 E，别把放水的指令刻进去。","For the last mark select the dotted blank on the right. Press E. Omit the release."):
        t("按下排从左第 ","Use lower die ")+n+t(" 枚，再按 E。旧轮最后一笔要留空。"," and press E. Leave the final mark blank.");
    case Roots:return h.index==1?t("先关中阀。两侧根床各有独立的供水管。","Close the middle tap first. The outer columns have their own supply."):
        t("打开从左第 ","Open tap ")+n+t(" 个阀，观察它上面的两株。",". Watch both roots above it.");
    }
    return {};
}

#include "game.h"
#include "cjk_font.h"
#include <algorithm>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <set>
#include <stdexcept>

namespace {
std::set<std::string> phrases;
void add(const std::string&s){if(!s.empty())phrases.insert(s);}
std::vector<uint32_t> codepoints(const std::string&s){
    std::vector<uint32_t> out;
    for(size_t i=0;i<s.size();){unsigned char lead=static_cast<unsigned char>(s[i++]);uint32_t cp=lead;int n=lead<128?0:lead<224?1:lead<240?2:3;if(n){cp=lead&((1u<<(6-n))-1);while(n--&&i<s.size())cp=(cp<<6)|(static_cast<unsigned char>(s[i++])&63);}out.push_back(cp);}
    return out;
}
}

int main(){
    using namespace sf;
    try {
        auto root=std::filesystem::temp_directory_path()/("soulforge-localization-"+std::to_string(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
        std::filesystem::create_directories(root);
#ifdef _WIN32
        if(_putenv_s("SOULFORGE_SAVE_DIR",root.string().c_str())!=0)throw std::runtime_error("Unable to isolate localization fixture");
#else
        if(setenv("SOULFORGE_SAVE_DIR",root.string().c_str(),1)!=0)throw std::runtime_error("Unable to isolate localization fixture");
#endif
        if(!std::getenv("SOULFORGE_SAVE_DIR")||std::filesystem::path(std::getenv("SOULFORGE_SAVE_DIR"))!=root)throw std::runtime_error("CRT environment mismatch");
        Game g;
        for(const auto&r:g.rooms)if(r.playable){add(r.name);add(r.subtitle);for(const auto&d:r.districts){add(d.name);add(d.subtitle);}for(const auto&o:r.objects){add(o.label);add(o.text);}}
        for(const auto&t:traitCatalog()){add(t.name);add(t.description);add("INHERITED: "+t.name);}
        for(int i=0;i<4;i++)add(bodyName(Body(i)));
        for(int i=0;i<3;i++){add(soulName(Soul(i)));add(weaponName(Weapon(i)));}
        for(int state=0;state<12;state++){
            g.save=Save{};
            if(state>=1)g.save.storyFlags.fill(true);
            if(state>=2){g.save.bosses.fill(true);g.save.collected.fill(true);}
            if(state==3)g.save.storyFlags[10]=false;
            if(state==4){g.save.storyFlags.fill(false);g.save.storyFlags[13]=true;}
            if(state==5){g.save.storyFlags.fill(false);g.save.storyFlags[14]=true;}
            if(state>=6){g.save.storyFlags.fill(false);g.save.bosses.fill(state>=7);g.save.endingOutcome=state>=7?state-7:0;g.save.storyFlags[19]=state==6;}
            for(int npc=0;npc<8;npc++)for(int node=0;node<4;node++){
                g.npcId=npc;g.dialogueNode=node;auto v=dialogueView(g);add(v.speaker);add(v.title);add(v.text);for(const auto&s:v.options)add(s);
            }
            for(const auto&e:journalEntries(g)){add(e.title);add(e.text);}
            for(const auto&q:questEntries(g)){
                add(q.title);add(q.objective);add(q.reward);
                for(const char*prefix:{"QUEST ACCEPTED: ","QUEST COMPLETED: ","READY TO TURN IN: ","TRACKING: "})add(std::string(prefix)+q.title);
                add("MAIN OBJECTIVE UPDATED: "+q.objective);
                for(const char*prefix:{"[Accept] ","[Turn in] ","[Progress] ","[Completed] "})add(std::string(prefix)+q.title);
                add(q.objective+"\nReward: "+q.reward);
            }
        }
        for(int stage=0;stage<8;stage++){
            g.save=Save{};g.save.bosses[0]=stage>=1;g.save.bodies[3]=stage>=2;g.save.souls[1]=stage>=3;g.save.bosses[1]=stage>=4;g.save.storyFlags[12]=stage>=5;g.save.bosses[2]=stage>=6;g.save.visited[12]=stage>=7;
            for(const auto&q:questEntries(g)){add(q.title);add(q.objective);add(q.reward);add("MAIN OBJECTIVE UPDATED: "+q.objective);}
        }
        for(const char*s:{"AREA CLEARED - THE FORWARD SHORTCUT IS OPEN","RESPAWN POINT SET - CLEARED ENEMIES STAY CLEARED","Clear the remaining enemies in this refuge to open its forward shortcut."})add(s);
        for(const char* s:{"Only an Abyssal body in the spirit realm can follow this drowned current.","Eight recovered memories can name this doorway. Return with them in the spirit realm.","The horizon will not open while the Hollow Sovereign still holds the Crown.","THE DAY AFTER THE FIRE","MAL","SERA","The first kiln cools. Names return to living voices, and the Veil becomes a shore that anyone may cross. When the borrowed light fades, dawn rises without a furnace to command it. For the first time, the world is allowed to change."})add(s);
        for(const char* s:{"SETTINGS","LANGUAGE","AUDIO","SCREEN SHAKE","FULLSCREEN","RETURN","ON","OFF","BEGIN A NEW JOURNEY","CONTINUE JOURNEY","THE FORGEMASTER'S JOURNAL","LEAVE THE FORGE","MEMORY INSCRIBED","THE CINDER WARDEN / EXPOSED","THE HOLLOW SOVEREIGN / UNBOUND","The starbridge is silent. Align the Dawn in matter and the Dusk in spirit.","This mechanism remembers sunlight. Return to the material realm with Q.","The resonator holds its note across both worlds.","THE STARBRIDGE AWAKENS - 30 shards. The eastern gate leads to the First Kiln.","DAWN ALIGNED - its counterpart waits on the blue stair in the spirit realm.","DUSK ALIGNED - its counterpart waits on the amber stair in the material realm.","Gather 30 shards to temper your vessel.","R TEMPER: 30 SHARDS / +10 VITALITY  (0/5)","[ E ]  SOULFORGE","SHARDS 42"})add(s);
        int untranslated=0,englishChanged=0;std::set<uint32_t> missingGlyphs;
        for(const auto&s:phrases){
            if(translate(s,Language::English)!=s){englishChanged++;std::cout<<"FAIL English changed: "<<s<<'\n';}
            auto zh=translate(s,Language::Chinese);bool chinese=false;
            for(auto cp:codepoints(zh)){
                if(cp>=0x3400&&cp<=0x9fff)chinese=true;
                if(cp<128)continue;
                auto found=std::lower_bound(CjkFont.begin(),CjkFont.end(),cp,[](const CjkGlyph&g,uint32_t value){return g.codepoint<value;});
                if(found==CjkFont.end()||found->codepoint!=cp)missingGlyphs.insert(cp);
            }
            if(!chinese&&s!="SOULFORGE"&&s!="[ E ]  SOULFORGE"){untranslated++;std::cout<<"FAIL Untranslated: "<<s<<'\n';}
        }
        for(auto cp:missingGlyphs)std::cout<<"FAIL Missing glyph U+"<<std::hex<<cp<<std::dec<<'\n';
        std::cout<<"Checked "<<phrases.size()<<" authored and dynamic phrases across both languages.\n";
        std::cout<<"Embedded glyphs: "<<CjkFont.size()<<". Untranslated: "<<untranslated<<". Missing glyphs: "<<missingGlyphs.size()<<". English changes: "<<englishChanged<<".\n";
        if(untranslated||englishChanged||!missingGlyphs.empty())return 1;
        std::cout<<"PASS bilingual story/world/quest/UI coverage and embedded glyph availability.\n";
        return 0;
    }catch(const std::exception&e){std::cerr<<"Localization check stopped: "<<e.what()<<'\n';return 2;}
}

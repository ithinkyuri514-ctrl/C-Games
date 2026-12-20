// Uses the isolated simulation harness in progression_tests.cpp.
void buriedStoryChecks(){
    auto g=fresh();
    auto speak=[&](){g.mode=Mode::Dialogue;g.npcId=0;g.dialogueNode=0;chooseDialogue(g,3);};
    check(quest(g,9).state==QuestState::Available,"Deep investigation must require acceptance");
    speak();check(g.save.storyFlags[22]&&g.save.trackedQuest==9&&quest(g,9).state==QuestState::Active,"Lys did not accept/track deep investigation");
    for(int id:{56,57,58}){
        const auto old=questEntries(g);bool found=false;
        for(size_t n=0;n<g.rooms[0].objects.size();n++)if(g.rooms[0].objects[n].kind==ObjectKind::Memory&&g.rooms[0].objects[n].id==id){g.nearObject=int(n);g.mode=Mode::Playing;g.interact();found=true;break;}
        check(found,"Missing deep quest record");g.updateQuestProgress(old);
    }
    check(quest(g,9).state==QuestState::Ready&&!g.save.storyFlags[23],"Finding records must prepare but not auto-complete quest");
    int shards=g.save.shards;speak();check(g.save.storyFlags[23]&&g.save.shards==shards+90,"Deep investigation reward missing");
    speak();check(g.save.shards==shards+90,"Repeated testimony duplicates reward");
    check(dialogueView(g).text.find("signature")!=std::string::npos,"Lys lacks changed testimony after return");
    Game loaded;check(loaded.save.storyFlags[23]&&loaded.save.trackedQuest==9&&loaded.save.collected[58],"Deep quest failed save roundtrip");
    auto journal=journalEntries(loaded);check(std::any_of(journal.begin(),journal.end(),[](const LoreEntry& e){return e.title=="THE WORKERS' TESTIMONY";}),"Recovered testimony missing from journal");
}

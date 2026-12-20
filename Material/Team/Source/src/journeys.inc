// Save 1 intentionally retains the original path. Inspecting a different
// journey in the title must never save the previous player into its file.
void Game::titleInput(const Input& in){
    bool accept=in.enterPressed||in.interactPressed;
    if(confirmRestart){
        if(in.leftPressed||in.rightPressed||in.upPressed||in.downPressed){
            selected^=1;sound(11,.35f);
        }
        if(in.escPressed||in.rightMousePressed||(accept&&selected==0)){
            confirmRestart=false;selected=1;sound(11,.45f);
        }else if(accept&&selected==1){
            sound(11);newGame();bell::begin(*this);
        }
        return;
    }
    int target=saveSlot;
    if(in.leftPressed)target=(target+2)%3;
    if(in.rightPressed)target=(target+1)%3;
    for(int i=0;i<3;i++)if(in.numberPressed[i])target=i;
    if(in.mousePressed&&in.mouseY>=294&&in.mouseY<322){
        if(in.mouseX>=193&&in.mouseX<234)target=(target+2)%3;
        if(in.mouseX>=406&&in.mouseX<447)target=(target+1)%3;
    }
    if(target!=saveSlot){
        journeyActive=false;saveSlot=target;save=Save{};load();
        route=city::State{};kit=pack::State{};logbook=wild::FieldLog{};
        selected=hasSave?1:0;writeSettings();sound(11,.45f);return;
    }
    int old=selected;
    if(in.upPressed)selected=(selected+4)%5;
    if(in.downPressed)selected=(selected+1)%5;
    if(old!=selected)sound(11,.35f);
    if(!accept)return;
    sound(11);
    if(selected==0){
        if(slotOccupied||hasSave){confirmRestart=true;selected=0;}
        else {newGame();bell::begin(*this);}
    }else if(selected==1){
        if(hasSave)continueGame();
    }else if(selected==2){
        mode=Mode::Codex;lorePage=0;endingSelection=1;
    }else if(selected==3){
        settingsReturn=Mode::Title;mode=Mode::Settings;selected=0;
    }else quit=true;
}

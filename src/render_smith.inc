void Renderer::playerSprite(int x,int y,Body body,int facing,float t,bool moving,bool spirit,const Game* pose){
    Wayfarer(*this,x,y,body,facing,t,moving,spirit,pose).paint();
}

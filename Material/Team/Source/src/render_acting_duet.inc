// The two readings share a clock, never the same breathing, eye or
// gesture track. All values are functions of shot time, including the
// time a tear spends in the corner of an eye. Seeking does not replay it.
namespace acting {
struct Reading {
    Delivery voice;
    float lean=0,nod=0,shoulder=0,smile=0,ache=0,arch=0,roll=0,wet=0;
    float cuff=0,wipe=0,neck=0,cover=0,point=0;
    int lid=0,gaze=0,y=0,mouth=0;
};
Reading portrait(float t,int scene,bool tang,Delivery voice={}){
    Reading a;
    a.voice=voice;
    float u=t+(tang?.22f:1.62f);
    float breathe=.85f*std::sin(2.1f*u)+.24f*std::sin(3.64f*u);
    float nod=0,close=0,down=0,turn=0,laugh=0,tremor=0,catchBreath=0;
    float focus=ease(t,.16f,.85f);
    float blinkPhase=t+(scene%8)*.64f;
    a.lid=blink(blinkPhase,tang?.26f:2.34f);
    a.smile=tang?.19f:0;
    a.arch=voice.stress*.75f;
    a.mouth=voice.mouth;
    auto shut=[&](float start,float last){
        close=std::max(close,hold(t,start,start+.085f,last,last+.13f));
    };
    auto tear=[&](float start,float roll){
        a.wet=ease(t,start,start+.65f);
        a.roll=ease(t,roll,roll+1.64f);
    };
    switch(scene){
    case 3: // The greeting he forgot to rehearse.
        if(tang){
            turn=.51f*beat(t,.4f,.75f,1.33f);
            a.arch+=1.74f*beat(t,.6f,1.07f,2.16f);
            nod=1.42f*beat(t,2.48f,2.96f,3.41f);
            a.smile+=.72f*ease(t,2.25f,3.9f);
            a.lean-=3.7f*ease(t,.76f,3.9f);
        }else{
            a.ache=hold(t,.15f,.6f,2.76f,3.79f);
            catchBreath=beat(t,.51f,.81f,1.76f);
            down=hold(t,.53f,.66f,1.78f,2.14f);
            turn=.55f*beat(t,1.44f,1.72f,2.46f);
            nod=3.7f*beat(t,.61f,1.63f,2.62f)+1.37f*beat(t,2.69f,3.12f,3.49f);
            shut(1.13f,1.32f);
            a.neck=.94f*beat(t,.42f,1.66f,2.77f);
            a.smile=.6f*ease(t,3.05f,3.92f);
        }
        break;
    case 4: // Teasing. Her eyes travel to the plank before the smile.
        down=hold(t,.71f,.85f,1.77f,1.96f);turn=down*.62f;
        a.smile=.22f+.73f*ease(t,1.76f,3.51f);
        a.arch+=1.5f*beat(t,.1f,.71f,1.38f);
        nod=1.65f*beat(t,.8f,1.62f,2.35f);
        a.point=hold(t,.62f,1.15f,1.59f,2.21f);
        shut(2.28f,2.41f);break;
    case 5:
        if(tang){a.smile=.97f;nod=beat(t,1.53f,1.92f,2.41f);}
        else{a.arch+=2.06f*beat(t,.07f,.54f,2.34f);a.lean+=3.16f*beat(t,.23f,.7f,1.71f);}
        break;
    case 6:
        down=ease(t,tang?.5f:1.06f,tang?.72f:1.29f);
        if(tang){a.point=hold(t,.45f,1.04f,2.92f,4.13f);a.smile=.76f;}
        nod=down*(tang?3.7f:5.3f);break;
    case 9: // She never looks up from his palm.
        down=1;nod=4.6f+beat(t,1.4f,2.72f,3.49f);
        a.smile=.42f+.52f*ease(t,.67f,2.12f);
        shut(1.28f,2.56f);shut(5.26f,5.92f);
        break;
    case 10:case 11:case 16:case 101:case 102:case 103:
        a.ache=.8f*focus;a.smile=0;
        if(scene==16||scene==102){
            down=1-ease(t,.18f,.78f);
            nod=4*(1-ease(t,.3f,1.28f));
            a.lean-=3.2f*ease(t,1.2f,3.39f);
            if(tang){a.wet=.72f;a.smile=.48f*beat(t,.12f,.96f,2.19f);}
        }else{
            bool speaker=(scene==11)==tang;
            down=speaker?hold(t,.47f,.71f,3.67f,4.56f):.71f*beat(t,1.36f,2.09f,3.57f);
            nod=down*(speaker?5.26f:2.12f);
            if(speaker){shut(1.29f,1.74f);a.neck=beat(t,2.22f,3.21f,4.67f);}
            else a.wet=.77f*ease(t,2.54f,4.19f);
        }
        break;
    case 13: // The little one in the basket. Hold the question open.
        a.smile=.62f*(1-ease(t,1.01f,2.38f));
        down=beat(t,.31f,.82f,1.74f);nod=2.45f*beat(t,.4f,1.32f,1.99f);
        a.ache=ease(t,1.52f,2.34f);a.arch+=2.4f*ease(t,1.83f,2.39f);
        a.lean-=4.23f*ease(t,1.61f,3.47f);
        catchBreath=beat(t,2.17f,2.79f,4.29f);a.wet=ease(t,2.16f,3.73f);
        a.neck=hold(t,1.71f,2.59f,3.66f,4.91f);
        shut(1.54f,1.69f);break;
    case 18:case 105:
        if(!tang){
            a.smile=scene==18?.79f*(1-ease(t,2.39f,3.98f)):0;
            down=hold(t,2.03f,2.51f,6.51f,7.18f);nod=5*beat(t,2.18f,4.78f,7.51f);
            a.neck=hold(t,2.36f,3.28f,5.66f,7.21f);
            a.ache=ease(t,2.11f,3.29f);shut(3.54f,4.89f);
            tear(3.26f,4.23f);
        }else{
            a.ache=ease(t,2.f,3.4f);a.lean-=3*ease(t,1.71f,5.42f);
            down=.9f*beat(t,2.67f,3.41f,4.38f);
            a.wet=.78f*ease(t,4.17f,6.52f);
        }break;
    case 19:case 106:
        a.ache=.72f*(1-ease(t,.81f,2.96f));
        a.smile=.27f+.59f*ease(t,.43f,2.96f);
        a.lean-=3.3f*ease(t,1.3f,3.91f);
        nod=2.7f*beat(t,1.1f,1.72f,2.71f);
        shut(1.53f,1.84f);a.arch+=1.62f*beat(t,2.12f,3.04f,4.21f);
        break;
    case 21:{
        float q=t-(tang?.21f:1.01f);
        laugh=hold(q,0,.59f,2.12f,3.68f);
        a.smile=.32f+ease(q,0,.66f)*.66f;
        nod=(tang?8.f:4.89f)*laugh;
        if(laugh>.63f)close=1;
        a.cover=tang?hold(q,.42f,1.07f,2.38f,3.39f):0;
        a.wet=tang?.8f*ease(q,1.07f,2.43f):0;
        catchBreath=beat(q,3.16f,3.77f,4.45f);
        break;}
    case 23:case 27:
        a.ache=ease(t,.55f,1.34f);a.smile=.32f*(1-a.ache);
        down=tang?hold(t,1.41f,1.86f,3.32f,3.86f):1-ease(t,.19f,.83f);
        nod=3.66f*down;
        if(tang){
            shut(2.13f,2.74f);a.wet=.73f*ease(t,2.62f,4.44f);
            if(scene==27){down=ease(t,3.74f,4.01f);nod+=down*4;}
        }break;
    case 32: // Sleeve brushes the tear once, between the two sentences.
        if(tang){
            a.cuff=hold(t,1.02f,1.67f,2.31f,3.14f);
            a.wipe=ease(t,1.69f,2.26f);
            shut(1.44f,2.45f);a.ache=.84f;
            a.smile=.78f-.45f*ease(t,2.79f,4.87f);
            a.wet=1-.73f*ease(t,1.7f,2.04f);
            a.roll=.36f*(1-a.wipe);
            down=hold(t,.53f,.72f,2.76f,3.11f);
            nod=3.25f*beat(t,.59f,2.04f,3.86f);
        }else{down=.73f*beat(t,1.32f,1.75f,2.56f);a.smile=.65f*ease(t,2.79f,5.42f);}
        break;
    case 33:case 34:
        a.smile=.68f;
        a.ache=.51f;a.wet=.85f;
        if(tang){nod=2*beat(t,.75f,1.47f,2.26f);a.arch+=beat(t,1.52f,2.69f,4.19f);}
        else{down=ease(t,2.52f,2.81f);nod=3.8f*ease(t,2.71f,3.7f);}
        break;
    case 35:
        if(!tang){
            down=hold(t,1.7f,2.02f,3.94f,4.43f);
            nod=6.52f*beat(t,1.75f,3.34f,5.19f);
            a.ache=ease(t,1.1f,1.87f);
            shut(2.14f,3.95f);tear(1.29f,2.16f);
            a.neck=hold(t,1.87f,2.81f,4.03f,5.22f);
            tremor=hold(t,1.9f,2.51f,3.67f,4.41f);
            catchBreath=beat(t,3.59f,4.23f,4.63f);
        }else{
            a.ache=ease(t,1.31f,2.09f);tear(2.87f,4.22f);
            a.lean-=4*ease(t,2.1f,4.16f);
            shut(4.46f,4.98f);nod=3.91f*beat(t,4.26f,4.78f,5.68f);
        }
        a.smile=.5f*ease(t,4.68f,5.92f);break;
    default:break;
    }
    float chuckle=laugh*std::sin(t*14.13f+(tang?.1f:1.4f));
    a.lid=std::max(a.lid,px(2*close));
    if(!voice.voiced&&laugh>.14f)a.mouth=chuckle>.32f?2:4;
    if(!a.mouth&&catchBreath>.49f)a.mouth=1;
    a.gaze=px(2*turn+down+.56f*beat(u,2.54f,2.83f,3.78f));
    a.y=px(1.63f*down)-int(!tang&&down<.26f&&a.ache<.86f);
    a.shoulder=.83f*breathe-2*catchBreath+chuckle*1.28f+tremor*std::sin(t*15.92f);
    a.nod=nod+.7f*breathe+1.48f*chuckle-.4f*catchBreath+.39f*voice.stress;
    a.lean+=.28f*breathe-.64f*nod-2.8f*laugh+.46f*tremor*std::sin(22*t);
    return a;
}
}

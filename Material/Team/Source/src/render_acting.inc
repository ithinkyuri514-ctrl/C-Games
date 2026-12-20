// The actors work in the same coordinate system as the rest of the
// hand-drawn art. Timings are in seconds. Rounding happens only at a joint
// or a final feature, independently of the display's refresh rate.
namespace acting {
using V=Scrawl::P;
float linear(float t,float start,float end){
    return std::clamp((t-start)/(end-start),0.f,1.f);
}
float ease(float t,float start,float end){
    float u=linear(t,start,end);return u*u*(3.f-2.f*u);
}
float beat(float t,float begin,float peak,float end){
    return ease(t,begin,peak)*(1-ease(t,peak,end));
}
float hold(float t,float begin,float rise,float fall,float end){
    return ease(t,begin,rise)*(1-ease(t,fall,end));
}
int px(float a){return int(std::lround(a));}
int between(int a,int b,float u){return px(a+(b-a)*u);}
V move(V a,V b,float u){return {between(a.u,b.u,u),between(a.v,b.v,u)};}
V arc(V a,V b,float u,float lift){
    V p=move(a,b,u);p.v-=px(lift*4*u*(1-u));return p;
}
// Solve a two-link chain to a planted hand/foot. A slight extension is
// permitted for the trailing folds of sleeves, but never invert a joint.
V bend(V a,V b,float upper,float lower,int sign){
    float x=float(b.u-a.u),y=float(b.v-a.v),l=std::sqrt(x*x+y*y);
    if(l<.01f)return {a.u+sign*px(upper),a.v};
    float d=std::clamp(l,std::abs(upper-lower)+.001f,upper+lower);
    float f=(d*d+upper*upper-lower*lower)/(2*d);
    float h=sign*std::sqrt(std::max(0.f,upper*upper-f*f));
    return {px(a.u+(x*f-y*h)/d),px(a.v+(y*f+x*h)/d)};
}
int lid(float t,float when,float speed=1){
    float age=(t-when)*speed;
    if(age<0||age>.215f)return 0;
    if(age<.045f||age>.16f)return 1;
    return 2;
}
int blink(float t,float offset){
    float phase=std::fmod(t+offset,8.13f);
    return std::max({lid(phase,.6f),lid(phase,3.86f),lid(phase,6.13f),lid(phase,6.46f,1.37f)});
}
struct Delivery {
    int mouth=0;          // pressed lips, slight opening, wide, round, teeth
    float jaw=0,stress=0;
    bool voiced=false,finished=false;
    float at=0;
};
// Chinese dialogue doubles as a beat sheet for the actors, independently
// of subtitle language. Only text inside quotes is spoken. Written action,
// catches in the breath, punctuation and the end of the line have silence.
Delivery line(const std::string& text,float t,float length=0.f,bool direct=false){
    Delivery d;
    if(t<.30f)return d;
    auto glyphs=utf8(text);
    std::vector<unsigned> words;
    words.reserve(glyphs.size());
    bool quotes=false,inside=false;
    auto letter=[](unsigned q){return (q>='a'&&q<='z')||(q>='A'&&q<='Z');};
    // English punctuation is part of the performance too. Never read
    // contractions as the end of an utterance, or articulate every letter
    // individually. Vowel groups give a word one or more syllable beats.
    for(size_t i=0;i<glyphs.size();i++){
        unsigned q=glyphs[i].cp;
        if((q==39||q==0x2019)&&i&&i+1<glyphs.size()&&letter(glyphs[i-1].cp)&&letter(glyphs[i+1].cp))continue;
        if(q==39||q==34)q=inside?0x300d:0x300c;
        if(q==0x2018||q==0x201c)q=0x300c;
        if(q==0x2019||q==0x201d)q=0x300d;
        if(q==0x300c)quotes=inside=true;
        if(q==0x300d)inside=false;
        if(letter(q)){
            bool got=false,vowel=false;
            for(;i<glyphs.size()&&letter(glyphs[i].cp);i++){
                unsigned c=glyphs[i].cp|32;
                bool v=c=='a'||c=='e'||c=='i'||c=='o'||c=='u'||c=='y';
                if(!vowel&&v){words.push_back(c);got=true;}
                vowel=v;
            }
            if(!got)words.push_back(q|32);
            --i;
        }else words.push_back(q);
    }
    bool voiced=direct&&!quotes;
    auto weight=[](uint32_t c){
        if(c==0x300c||c==0x300d||c==0x201c||c==0x201d)return .24f;
        if(c==0x2026)return 2.62f;
        if(c==0x3002||c==0xff1f||c==0xff01||c=='.'||c=='?'||c=='!')return 1.85f;
        if(c==0xff0c||c==0x3001||c==','||c==0x2014)return 1.24f;
        if(c==' '||c=='\n')return .5f;
        return 1.f;
    };
    float sum=0;
    for(auto cp:words)sum+=weight(cp);
    if(length<=0)length=.65f+.176f*sum;
    float speed=std::clamp((length-.79f)/std::max(1.f,sum),.096f,.27f);
    float u=(t-.30f)/speed;
    d.at=std::clamp(u/std::max(1.f,sum),0.f,1.f);
    bool attack=true;
    for(auto cp:words){
        if(cp==0x300c||cp==0x201c)voiced=true;
        if(cp==0x300d||cp==0x201d)voiced=false;
        float w=weight(cp);
        bool pause=w>1.f||w==.24f||w==.5f;
        if(u>=w){u-=w;attack=pause;continue;}
        if(!voiced||pause)return d;
        d.voiced=true;
        float p=u/w;
        d.stress=beat(p,.01f,.32f,1.f)*(attack?1.f:.56f);
        d.jaw=beat(p,0.f,.39f,1.05f);
        if(p>.94f||p<.04f)return d;
        if((cp==0x4e0d||cp==0x522b||cp==0x9762||cp==0x6015||cp==0x660e)&&p<.29f)return d;
        if(cp==0x6211||cp==0x8239||cp==0x56de||cp==0x4f60||cp==0x597d||cp==0x6709||cp=='o'||cp=='u')d.mouth=3;
        else if(cp==0x662f||cp==0x77e5||cp==0x7b11||cp=='s'||cp=='i')d.mouth=4;
        else d.mouth=attack||cp%4==1?2:1;
        return d;
    }
    d.finished=true;
    return d;
}
}

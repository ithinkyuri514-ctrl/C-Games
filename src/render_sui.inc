// A new portrait for the service line, in the same two-pixel grid as the
// innkeeper. Sui's headlamp, copper ear tubes and patched cuffs are work gear.
struct SuiAtGate {
    using C=uint32_t;
    struct Point {int a,b;};
    Renderer& r;
    int x,y;
    float t;
    static constexpr C night=0x0a1020,hair=0x1e192a,auburn=0x40233a,curl=0x784042,ear=0xc1694c,
        rose=0xe78a60,skin=0xffb973,sun=0xffe09a,shine=0xffffd5,eye=0x8ae7c2,
        hood=0x17313e,oil=0x1c5759,sea=0x369080,wet=0x80c7a2,
        belt=0x482533,leather=0x834238,copper=0xd0783e;
    void slab(std::initializer_list<Point> pts,C c){
        int a=200,b=-200;
        for(auto p:pts){a=std::min(a,p.b);b=std::max(b,p.b);}
        for(int j=a;j<b;j++){
            std::array<int,48> cuts{};int n=0;
            Point p=*(pts.end()-1);
            for(auto q:pts){
                if((p.b<=j&&j<q.b)||(q.b<=j&&j<p.b))cuts[n++]=p.a+(q.a-p.a)*(j-p.b)/(q.b-p.b);
                p=q;
            }
            std::sort(cuts.begin(),cuts.begin()+n);
            for(int i=1;i<n;i+=2)r.rect(x+cuts[i-1]*2,y+2*j,(cuts[i]-cuts[i-1]+1)*2,2,c);
        }
    }
    void ln(int a,int b,int u,int v,C c){r.line(x+a*2,y+b*2,x+u*2,y+v*2,c);}
    void ball(int a,int b,int w,C c){r.circle(x+a*2,y+b*2,w*2,c);}
    void box(int a,int b,int w,int h,C c){r.rect(x+a*2,y+b*2,w*2,h*2,c);}
    void draw(bool happy){
        // Oilskin and the cable harness.
        slab({{-144,149},{-135,92},{-97,58},{-95,27},{-60,3},{-20,7},{32,36},{50,68},{75,96},{83,150}},night);
        slab({{-134,136},{-129,91},{-93,61},{-90,31},{-48,14},{-15,34},{-4,58},{53,77},{74,105},{76,136}},hood);
        slab({{-131,116},{-125,85},{-94,60},{-77,62},{-42,91},{-11,131},{-71,116},{-83,96},{-78,78},{-116,95}},oil);
        slab({{-123,88},{-95,60},{-81,60},{-96,67},{-115,92},{-104,89},{-123,107}},sea);
        slab({{-86,39},{-53,36},{-15,61},{40,43},{52,62},{8,117},{-34,100},{-57,66},{-86,58}},oil);
        slab({{-86,39},{-42,49},{-12,65},{36,41},{51,53},{29,48},{23,58},{-18,81},{-39,59},{-82,45}},sea);
        ln(-84,39,-45,46,wet);ln(-45,46,-15,61,wet);ln(-13,62,40,43,wet);
        slab({{-76,55},{-57,51},{-33,65},{-8,93},{3,133},{-27,132},{-39,84}},belt);
        slab({{-73,57},{-60,55},{-30,80},{-11,111},{-22,109},{-43,82}},leather);
        ln(-67,55,-27,84,copper);ln(-27,84,-13,124,copper);
        for(int i=0;i<3;i++){ball(-53+i*10,69+i*10,3,hair);ball(-53+i*10,69+i*10,2,copper);box(-54+i*10,67+i*10,2,1,sun);}
        for(int i=0;i<6;i++){
            ln(4+i*6,95-i*6,18+i*6,86-i*5,i%2?wet:oil);
            ln(16+i*6,87-i*5,29+i*6,102-i*4,i%2?sea:wet);
        }
        // Wet braids, side light, unpainted jaw.
        for(int i=0;i<8;i++){
            int u=-57-i*3+(i%2)*5,v=-14+9*i;
            ball(u,v,16,night);ball(u+1,v-3,12,auburn);ball(u+4,v-5,10,hair);
            ln(u-11,v-4,u-7,v+5,curl);
        }
        slab({{-77,-43},{-43,-75},{4,-70},{56,-51},{54,-19},{60,-7},{56,1},{68,12},{59,16},{59,24},{55,26},{56,34},{48,43},{21,44},{-11,62},{-47,40},{-62,7}},night);
        slab({{-38,-47},{12,-52},{49,-40},{50,-20},{57,-7},{54,1},{65,12},{57,14},{56,23},{52,25},{53,34},{46,41},{21,40},{-20,56},{-38,32}},curl);
        slab({{-19,-33},{43,-40},{50,-14},{56,-7},{53,3},{64,12},{55,13},{54,23},{50,25},{52,34},{45,39},{27,39},{-10,19}},ear);
        slab({{6,-30},{41,-34},{51,-14},{55,-8},{52,1},{63,11},{56,12},{52,22},{45,25},{49,29},{48,34},{42,37},{29,37},{21,31},{24,25},{9,15}},rose);
        slab({{47,-16},{56,-7},{52,2},{65,11},{55,12},{51,8},{54,8},{49,3}},skin);
        slab({{21,-4},{36,-6},{46,0},{46,11},{32,16},{17,8}},skin);
        ln(52,3,63,11,sun);ln(61,11,64,11,shine);ln(56,12,52,12,curl);
        ln(53,21,42,22,hair);ln(42,22,38,happy?19:23,hair);ln(52,24,44,24,skin);
        ln(51,31,46,36,sun);ln(45,36,34,36,skin);
        // Thick brows and freckles. The eyes stay open while asking a question.
        slab({{19,-12},{30,-19},{45,-21},{51,-17},{35,-16},{22,-11}},hair);
        ln(21,-10,38,-14,ear);
        bool blink=std::sin(t*2+.4f)>.982f;
        if(!blink){
            slab({{26,-4},{35,-10},{44,-10},{49,-5},{43,1},{30,-1}},auburn);
            slab({{30,-4},{37,-8},{43,-8},{47,-5},{42,-1},{34,-1}},sun);
            ball(41,-5,4,hair);box(40,-4,3,3,eye);box(42,-8,2,2,shine);box(39,-3,2,1,wet);
        }
        ln(23,-6,30,-4,hair);ln(29,-4,38,blink?-2:-10,hair);ln(38,blink?-2:-10,49,-6,hair);
        ln(32,1,41,3,ear);
        for(Point p:std::array<Point,8>{{{19,5},{26,6},{32,8},{35,5},{28,10},{43,6},{48,8},{51,7}}})box(p.a,p.b,1,1,curl);
        // Green lacquer on her cheek matches the handle of the receiver.
        slab({{10,7},{15,7},{29,17},{17,13},{14,17},{8,14}},oil);
        ln(15,11,24,15,sea);box(27,18,2,1,oil);box(6,12,2,1,sea);
        slab({{-55,-39},{-14,-51},{28,-39},{41,-28},{32,-19},{31,-27},{18,-20},{10,1},{13,-15},{-4,10},{-6,29},{-1,39},{-12,35},{-18,23},{-36,19},{-44,46},{-66,34}},hair);
        for(int i=0;i<5;i++){
            ln(4-i*5,-29,0-i*6,-9,i%2?curl:auburn);
            ln(-i*6,-9,-9-i*7,10,i%2?auburn:curl);
            ln(-10-i*7,9,-8-i*7,23,i%2?curl:auburn);
        }
        ln(8,-15,6,9,auburn);ln(6,9,11,21,hair);
        ln(4,9,8,27,wet);box(7,26,2,2,shine);
        // Helmet with rolled copper rim, grommets, reflector and a glass lamp.
        slab({{-73,-2},{-78,-35},{-64,-68},{-37,-82},{-2,-89},{38,-82},{57,-61},{62,-43},{78,-38},{75,-30},{27,-33},{-18,-17}},night);
        slab({{-69,-13},{-74,-40},{-58,-66},{-34,-79},{-4,-85},{33,-79},{51,-64},{58,-42},{8,-37}},hood);
        slab({{-64,-27},{-64,-48},{-51,-67},{-27,-77},{5,-82},{36,-73},{48,-54},{52,-41},{32,-44},{6,-58},{2,-48},{-30,-38}},oil);
        slab({{-57,-51},{-46,-66},{-11,-80},{19,-77},{42,-65},{35,-65},{10,-71},{-17,-68}},sea);
        ln(-47,-67,-15,-79,wet);ln(-15,-79,19,-77,wet);ln(20,-76,36,-70,skin);
        for(int j=0;j<4;j++){
            ln(-45+j,-22,-31+j,-60,j?oil:copper);
            ln(-31+j,-60,-14+j,-80,j?oil:sun);
        }
        slab({{-79,-10},{-46,-31},{4,-44},{56,-45},{76,-37},{61,-32},{27,-35},{-13,-22},{-70,-1}},belt);
        for(int i=0;i<4;i++){
            ln(-76,-9+i,-32,-30+i,i?copper:sun);ln(-32,-30+i,15,-42+i,i?copper:sun);ln(15,-42+i,65,-41+i,i?copper:sun);
        }
        for(int i=0;i<7;i++){ball(-64+14*i,-15-i*4,2,belt);box(-65+14*i,-16-i*4,2,1,sun);}
        ball(43,-60,19,night);ball(43,-60,17,leather);ball(44,-60,15,copper);ball(45,-60,13,hood);
        ball(48,-61,11,sea);ball(49,-61,9,sun);ball(52,-62,6,shine);
        r.glow(x+103,y-124,80,0xffaf56,.45f);
        ball(-31,-2,20,night);ball(-31,-2,17,copper);ball(-31,-2,15,belt);
        ball(-31,-2,12,hood);ball(-31,-2,9,oil);ball(-31,-2,6,night);
        for(int j=0;j<7;j++){
            ln(-33+j,13,-25+j,46,j==1?skin:j<3?copper:belt);
            ln(-25+j,46,3+j,66,j==1?skin:j<3?copper:belt);
            ln(3+j,66,76+j,45,j==1?skin:j<3?copper:belt);
        }
        // Rubber speaking cup and fingerless mitt.
        for(int i=0;i<31;i++){
            int width=6+(30-i)*(30-i)/63;
            box(74+i,26+i/3-width,1,width*2,i%11<2?copper:i<6?hood:oil);
            box(74+i,26+i/3-width,1,2,i%7?sea:sun);
        }
        ball(104,36,10,belt);ball(104,36,7,copper);ball(104,36,4,hair);
        for(int i=0;i<9;i++)ln(98+i,39,72+i,92,i==0?sun:i<3?copper:leather);
        slab({{64,129},{68,84},{73,64},{87,58},{116,68},{128,110},{125,132}},night);
        slab({{71,126},{71,86},{80,66},{101,62},{114,74},{123,112},{114,134}},oil);
        for(int k=0;k<4;k++){
            int a=82-k*2,b=44+k*6;
            box(a-3,b-2,27,8,belt);box(a-2,b-1,24,6,leather);
            box(a,b,15,4,rose);box(a+3,b,11,1,skin);
        }
        ln(72,92,83,78,wet);ln(83,78,108,81,wet);ln(86,76,114,80,sea);
        for(int i=0;i<16;i++){
            int a=int(hash(i,2)%114)-64,b=int(hash(i,5)%42)-80;
            box(a,b,1,2,i%2?wet:sea);
        }
    }
};

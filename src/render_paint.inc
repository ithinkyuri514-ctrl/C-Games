// Small integer-coordinate paint box shared by the pier, the boatyard
// and the moving sets. One sample per art pixel, including the silhouettes.
struct Scrawl {
    using C=uint32_t;
    struct P {int u,v;};
    using Chain=std::initializer_list<P>;
    Renderer& r;
    int x=0,y=0,z=1,d=1,sub=1;
    // A 3x medium shot uses the finer half-cell actor grid. Snap both
    // endpoints to the same lattice so neighbouring fills stay joined.
    int unit(int a)const{return sub==1?a*z:(a*z+(a>=0?1:-1))/2;}
    int tx(int u)const{return x+unit(u)*d;}
    int ty(int v)const{return y+unit(v);}
    void b(int u,int v,int w,int h,C c)const{
        if(sub==1){r.rect(tx(d==1?u:u+w-1),ty(v),w*z,h*z,c);return;}
        int span=unit(u+w)-unit(u);
        r.rect(d==1?tx(u):tx(u+w)+unit(1),ty(v),span,unit(v+h)-unit(v),c);
    }
    void p(int u,int v,C c)const{b(u,v,1,1,c);}
    void oval(int u,int v,int w,int h,C c)const{
        if(h<1||w<1){p(u,v,c);return;}
        for(int a=-h;a<=h;a++){
            int span=int(.42f+std::sqrt(std::max(0.f,1.f-float(a*a)/((h+.22f)*(h+.22f))))*w);
            b(u-span,v+a,1+span*2,1,c);
        }
    }
    void seg(int u,int v,int a,int e,C c,int wd=1)const{
        if(z==1&&sub==1&&wd==1){r.line(tx(u),ty(v),tx(a),ty(e),c);return;}
        int dx=std::abs(a-u),sx=u<a?1:-1,dy=-std::abs(e-v),sy=v<e?1:-1,err=dx+dy;
        for(;;){
            b(u-wd/2,v-wd/2,wd,wd,c);
            if(u==a&&v==e)break;
            int err2=err*2;
            if(err2>=dy){err+=dy;u+=sx;}
            if(err2<=dx){err+=dx;v+=sy;}
        }
    }
    void pen(C c,Chain points,int w=1)const{
        auto prev=*points.begin();
        for(auto a:points){seg(prev.u,prev.v,a.u,a.v,c,w);prev=a;}
    }
    void fill(C c,Chain path)const{
        int low=path.begin()->v,high=low;
        for(auto a:path){low=std::min(low,a.v);high=std::max(high,a.v);}
        int cuts[64];
        for(int row=low;row<=high;row++){
            int n=0;
            auto last=*(path.end()-1);
            for(auto a:path){
                if((a.v>row)!=(last.v>row)&&n<64){
                    int t=last.u+int(std::lround((row-last.v+.5f)*(a.u-last.u)/(a.v-last.v)));
                    int j=n++;
                    while(j>0&&cuts[j-1]>t){cuts[j]=cuts[j-1];--j;}
                    cuts[j]=t;
                }
                last=a;
            }
            for(int i=1;i<n;i+=2)b(cuts[i-1],row,cuts[i]-cuts[i-1]+1,1,c);
        }
    }
    void gleam(int u,int v,int n,C c,float a)const{r.glow(tx(u),ty(v),unit(n),c,a);}
    void star(int u,int v,int n,C c)const{b(u,v-n,1,n*2+1,c);b(u-n,v,n*2+1,1,c);}
};

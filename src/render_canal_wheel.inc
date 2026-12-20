void Canal::bearing(int u,int v,int radius,float angle,bool gear,bool paddles){
    int n=std::max(radius/6,4);
    arc(u,v,radius,radius,iron,n+1);
    arc(u,v,radius-1,radius-1,brick,n-1);
    arc(u,v,radius-3,radius-3,trim,1);
    if(radius>=35)arc(u,v,radius-11,radius-11,wall,3);
    for(int j=0;j<16;j++){
        float l=angle+j*.39269908f;
        auto at=[&](int rr){return P{u+cosine(l,rr),v+sine(l,rr)};};
        P p0=at(radius-4),p1=at(radius),p2=at(radius+(paddles?n+6:n/2));
        if(gear)seg(p1.u,p1.v,p2.u,p2.v,wall,std::max(3,n-2));
        if(j%2==0){
            seg(u,v,p1.u,p1.v,iron,n);
            seg(u-1,v-1,p0.u,p0.v,brick,n/2);
            if(paddles){
                seg(p0.u,p0.v,p2.u,p2.v,roof,n);
                seg(p0.u,p0.v-2,p2.u,p2.v-2,trim,1);
            }
        }
        oval(p1.u,p1.v,1,1,trim);
    }
    oval(u,v,n+4,n+4,roof);oval(u,v,n+2,n+2,trim);
    oval(u,v,n,n,iron);b(u-2,v-2,4,4,glass);
}

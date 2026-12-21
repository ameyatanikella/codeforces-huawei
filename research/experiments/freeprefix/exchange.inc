   if(((bits>>11)&255)<fourRate){
    int a=min(i,j),c=max(i,j),k=c-a;
    if(k<2)continue;
    int l=1+r.range(1+r.range(length)),m=(bits&256)?l:1+r.range(1+r.range(length));
    int b=a+l,d=c+m;
    if(bits&64)b=a,d=c,a-=l,c-=m;
    if(a<0||b>=c||d>N)continue;
    int st=s.p[a],en=s.p[c];
    if(a+d-b>hi[st]+6||a<lo[en]-6)continue;
    Move move;move.type=2;move.a=a;move.b=b;move.j=c;move.c=d-1;
    auto cross=[&](int h,int k){
     int x=s.at(h-1),y=s.at(k-1),v=s.at(h),w=s.at(k);
     uint32_t old1=sr(x,v),old2=sr(y,w),r1=sr(x,w),r2=sr(y,v);
     move.dGi+=int((r1&131071)+(r2&131071))-int((old1&131071)+(old2&131071));
     move.dEi+=int((r1>>17)+(r2>>17))-int((old1>>17)+(old2>>17));
     return penalty(x,v)+penalty(y,w)-penalty(x,w)-penalty(y,v);
    };
    int h=cross(a,c)+cross(b,d);
    move.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
    if(s.cost+move.dC>B)continue;
    double plus=deltaF(s,move,1)+toll*h;
    if(plus+wmul*violation<=1.e-11)continue;
    int diff=0;
    auto valid=[&](int start,int finish,int dx){
     for(int q=start;q<finish;q++){
      int v=s.p[q],at=q+dx;
      int miss=max(0,max(lo[v]-at,at-hi[v]));
      if(miss>(hard?0:6))return false;
      diff+=miss-window[v];
     }
     return true;
    };
    if(!valid(a,b,d-b)||!valid(c,d,a-c)||(m!=l&&!valid(b,c,m-l))||plus-wmul*diff<=1.e-11||!fourPrec(s,move))continue;
    applyMove(s,move);
    violation+=diff;
    if(diff||violation)for(int q=a;q<d;q++){int v=s.p[q];window[v]=max(0,max(lo[v]-q,q-hi[v]));}
    stale=0;accept++;
    if(!violation&&s.F()>BEST_F+1e-12){offerBest(s);wait=0;}
    continue;
   }

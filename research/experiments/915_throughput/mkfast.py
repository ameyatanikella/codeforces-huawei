#!/usr/bin/env python3
"""mkfast.py SRC OUT [stage]: same search, fewer distant memory reads"""
import sys
s=open(sys.argv[1]).read();STAGE=int(sys.argv[3]) if len(sys.argv)>3 else 99
def r(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:90],s.count(a));s=s.replace(a,b)
def body(sig,new,end='\n}\n'):
    global s
    assert s.count(sig)==1,(sig,s.count(sig));i=s.index(sig);j=s.index(end,i)+len(end);s=s[:i]+new+s[j:]
# 1. value of the link leaving every agent, kept with the route
r('static uint32_t junction[505][505];\n','')
r('struct State{\n vector<int>p,pos;\n vector<ll>PO,PP;\n','static uint32_t junction[505][505];\nstruct State{\n vector<int>p,pos;\n vector<ll>PO,PP;\n uint32_t link[506]={};\n')
r('   PP[k+1]=PP[k]+PIN[p[k]];\n  }\n }\n double F()const{','   PP[k+1]=PP[k]+PIN[p[k]];\n  }\n  for(int k=max(a-1,0);k<=c;k++)join(k);\n }\n void join(int k){\n  int u=p[k];link[u]=k+1<N?junction[u][p[k+1]]:0;\n }\n double F()const{')
# block exchange: three links change
r(''' if(w.freeAll){applyMove(s,m);return;}

 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];''',''' if(w.freeAll){applyMove(s,m);return;}

 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];''')
r(' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n}\nstruct Chronicle{',' if(m.a)s.join(m.a-1);s.join(m.a+y-1);s.join(m.c);\n s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n}\nstruct Chronicle{')
# tables are rebuilt when the walk starts and when the problem is mirrored
r(' if(shortlist)initQ(shortlist);\n',' if(shortlist)initQ(shortlist),s.rebuild(0,N-1);\n')
r(' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);refreshBad(s);',' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n s.rebuild(0,N-1);BEST.rebuild(0,N-1);\n refreshValues(s);refreshBad(s);')
r('     s=BEST;\n     if(soft){','     s=BEST;s.rebuild(0,N-1);\n     if(soft){')
# 2. relief from the link value instead of a second table
body('struct Relief{','''struct Relief{
 double strength=0,hurdle=0,slope,unit,limit,base=0,rr[506],bb[506];
 void init(){strength=0;}
 void update(const State&s,double frac){
  slope=.001*s.invQG;unit=.001+38*min(.01,s.invQG);
  double loss[505];
  copy_n(res,N,rr);copy_n(bid,N,bb);rr[N]=bb[N]=-1e9;
  for(int k=0;k<N-1;k++){
   int u=s.p[k],v=s.p[k+1];unsigned e=s.link[u];
   loss[k]=res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;
  }
  int x=N-1-max(1,N/32);
  nth_element(loss,loss+x,loss+N-1);
  double h=loss[x]+.035*unit;
  if(!base)base=h;
  else base+=.22*(h-base);
  hurdle=max(.03*unit,base);
  strength=.855;
  strength*=clamp(.958-frac,0.,.16)*6.25;
  limit=.70*unit;
 }
 inline float one(int u,int v,uint32_t e)const{
  double z=rr[u]+bb[v]-(e&524287)*slope+(e>>19)*.000002;
  return float(strength*clamp(z-hurdle,0.,limit));
 }
 inline double local(int x,int y,int z,int A,int B,int C,uint32_t e,uint32_t f,uint32_t g,uint32_t h,uint32_t i,uint32_t j)const{
  return one(x,B,e)+one(y,C,f)+one(z,A,g)-one(x,A,h)-one(y,B,i)-one(z,C,j);
 }
 inline double add(const State&s,const Move&m)const{
  if(!strength||m.type)return 0.;
  int a=m.a,b=m.b,c=m.c;
  int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[c],A=s.p[a],B=s.p[b],C=c+1<N?s.p[c+1]:N;
  return local(x,y,z,A,B,C,junction[x][B],junction[y][C],junction[z][A],s.link[x],s.link[y],s.link[z]);
 }
} relief;
''','\n} relief;\n')
# 3. current links come from the route
r('  int x=s.p[k-1],y=s.p[k];\n  uint32_t e=junction[x][y];\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];','  int x=s.p[k-1],y=s.p[k];\n  uint32_t e=s.link[x];\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];')
r(' uint32_t g=junction[i][D]+junction[j][C]+junction[k][A],h=junction[i][A]+junction[j][D]+junction[k][C];\n m.dGi=int(g&524287)-int(h&524287);',' uint32_t g=junction[i][D]+junction[j][C]+junction[k][A],h=s.link[i]+s.link[j]+s.link[k];\n m.dGi=int(g&524287)-int(h&524287);')
r(' uint32_t l=junction[u][v],h=junction[u][x]+junction[y][v];',' uint32_t l=junction[u][v],h=s.link[u]+s.link[y];')
r('  uint32_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];','  uint32_t ge=l+junction[y][d]+junction[o][x],old=h+s.link[o];')
r(' unsigned sub=junction[i][x]+junction[u][f]+junction[t][v]+junction[y][j];',' unsigned sub=s.link[i]+s.link[u]+s.link[t]+s.link[y];')
r('  unsigned A=add+junction[k][x]+junction[y][z],B0=sub+junction[k][z];','  unsigned A=add+junction[k][x]+junction[y][z],B0=sub+s.link[k];')
r('  double p0=loss(a-1,a),p1=loss(b-1,b),p2=loss(c-1,c);','''  auto held=[&](int i,int j){
   if(i<0||j==N)return 0.;
   int x=s.p[i],y=s.p[j];unsigned q=s.link[x];
   return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  double p0=held(a-1,a),p1=held(b-1,b),p2=held(c-1,c);''')
# 4. chain step: list candidates, load their links together, then judge them in the same order
i=s.index('  for(int t=-tc;t<trials;t+=t<0?1:2){\n');j=s.index('   double val=room+deltaF(s,h,1,price)+bonus;')
s=s[:i]+'''  // List every candidate first. The two new links of each lie far apart
  // in memory, so ask for all of them before the first is judged.
  static struct Pair{int i,j,a,b,xi,yi,xj,yj;ll po,pp,O2,P2;uint32_t two;}pairs[96];
  static struct Seen{int L,C,D,xk,yk,q;ll dC;}seen[160];
  int np=0,ns=0;
  const int*P=s.p.data(),*Q=s.pos.data();const ll*TO=s.PO.data(),*TP=s.PP.data();
  auto pair=[&](int i,int j){
   auto&q=pairs[np];
   if(i==j||i==j+1){q.i=-1;return;}
   q.i=i;q.j=j;q.a=min(i,j);q.b=max(i,j);
   q.xi=i==g?a0:P[i-1];q.yi=i==g?b0:i==N?N:P[i];q.xj=j==g?a0:j?P[j-1]:N;q.yj=j==g?b0:P[j];
   q.po=TO[i];q.pp=TP[i];q.O2=TO[j]-q.po;q.P2=TP[j]-q.pp;
   q.two=s.link[q.xi]+s.link[q.xj];
   __builtin_prefetch(&junction[q.xi][q.yj]);
  };
  auto list=[&](int id,int k){
   const auto&q=pairs[id];
   if(k==q.a||k==q.b)return;
   int L=min(q.a,k),D=max(q.b,k),C=q.a+q.b+k-L-D;
   if(L==m.a&&D-1==m.c&&C==cuts[1])return;
   if(!w.freeAll&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8))return;
   int xk=k?P[k-1]:N,yk=k<N?P[k]:N;
   __builtin_prefetch(&junction[q.xj][yk]);__builtin_prefetch(&junction[xk][q.yi]);
   seen[ns++]={L,C,D,xk,yk,id,(TO[k]-q.po)*q.P2-(TP[k]-q.pp)*q.O2};
  };
  for(int t=tc;t--;){
   auto&o=options[t];pair(o.i,o.j);
   if(pairs[np].i>=0)list(np++,o.k);
  }
  if(trials){
   const int first=np;
   for(int z0=0;z0<span&&z0*2<trials;z0++,np++){
    int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;
    if(z<limit)pair(g,Q[PREF[u*24+z]&65535]);
    else pair(Q[invQ[v][z-limit]]+1,g);
   }
   for(int t=0,z=0,gap=1;t<trials;t+=2){
    const int id=first+z;const auto&q=pairs[id];
    if(q.i>=0){
     list(id,q.i>q.j?max(q.a+1,q.b-gap):max(0,q.a-gap));
     list(id,q.i>q.j?min(q.b-1,q.a+gap):min(N,q.b+gap));
    }
    if(++z==span)z=0,++gap;
   }
  }
  for(int t=0;t<ns;t++){{
   const auto&o=seen[t];const auto&q=pairs[o.q];
   const int L=o.L,C=o.C,D=o.D,xi=q.xi,yi=q.yi,xj=q.xj,yj=q.yj,xk=o.xk,yk=o.yk;
   Move h;h.a=L;h.b=C;h.c=D-1;h.dC=o.dC;
   uint32_t e1=junction[xi][yj],e2=junction[xj][yk],e3=junction[xk][yi],A=e1+e2+e3,Z=q.two+s.link[xk];
   h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
   // Concavity bounds the log gain from above. Screen before the
   // more expensive window, budget and precedence checks.
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   double bonus=0;
   if(relief.strength){
    if(rem+pressure*d+.72*scal<=bound)continue;
    rem+=bonus=relief.local(xi,xj,xk,yi,yj,yk,e1,e2,e3,s.link[xi],s.link[xj],s.link[xk]);
   }
   if(rem+pressure*d<=bound)continue;
   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});
   if(p==w.forbidden||rem<=pressure*p+bound)continue;
'''+s[j:]
r('  int z0=0,len=1;\n  int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];','  const int a0=s.p[g-1],b0=s.p[g];')
r('''    auto weak=[&](int x,int y){
     if(x==N||y==N)return 0.;
     double q=res[x]+bid[y];
     uint32_t e=junction[x][y];''','''    auto weak=[&](int x,int y,uint32_t e){
     if(x==N||y==N)return 0.;
     double q=res[x]+bid[y];''')
r('    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});','    double opt=max({weak(xi,yj,e1),weak(xj,yk,e2),weak(xk,yi,e3)});')
r('    int x=s.p[L],y=s.p[D-1];\n    if(tick-dead[x][y]<timeoutR)','    int x=P[L],y=P[D-1];\n    if(tick-dead[x][y]<timeoutR)')
open(sys.argv[2],'w').write(s)

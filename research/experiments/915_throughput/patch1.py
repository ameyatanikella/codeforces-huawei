import re,sys
s=open('base.cpp').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(a[:80],s.count(a)); s=s.replace(a,b)
# --- link cells
r('static uint32_t junction[505][505];','''struct Link{uint32_t j;float r;};
// LT is the transpose of LK. LE holds the links installed in the walk.
static Link LK[505][505],LT[505][505],LE[505];
static void relink(const State&s,int a,int c){
 for(int k=max(a,1);k<=min(c+1,N-1);k++)LE[s.p[k-1]]=LK[s.p[k-1]][s.p[k]];
 LE[s.p[N-1]]={};
}''')
r('for(int i=0;i<=N;i++)junction[i][N]=junction[N][i]=0;','for(int i=0;i<=N;i++)LK[i][N]=LK[N][i]=LT[i][N]=LT[N][i]={};')
r('for(int v=0;v<N;++v)junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);','for(int v=0;v<N;++v)LK[u][v].j=LT[v][u].j=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);')
# --- rebates
r(' float rebate[505][505];\n','')
r('rebate[u][v]=float(strength','LK[u][v].r=LT[v][u].r=float(strength')
r('  return rebate[x][B]+rebate[y][C]+rebate[z][A]-rebate[x][A]-rebate[y][B]-rebate[z][C];','  return LK[x][B].r+LK[y][C].r+LT[A][z].r-LE[x].r-LE[y].r-LE[z].r;')
r('''   LK[u][v].r=LT[v][u].r=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
''','''   LK[u][v].r=LT[v][u].r=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
  relink(s,0,N);
''')
# generic junction[x][y] -> LK[x][y].j
def conv(t):
    out='';i=0
    while True:
        q=t.find('junction[',i)
        if q<0:return out+t[i:]
        out+=t[i:q]+'LK';p=q+8
        for _ in range(2):
            d=0;b=p
            while True:
                if t[p]=='[':d+=1
                if t[p]==']':
                    d-=1
                    if d==0:p+=1;break
                p+=1
            out+=conv(t[b:p])
        out+='.j';i=p
s=conv(s)
# --- installed links in quick / fan / arch / filter
r('h=LK[i][A].j+LK[j][D].j+LK[k][C].j;','h=LE[i].j+LE[j].j+LE[k].j;')
r('uint32_t l=LK[u][v].j,h=LK[u][x].j+LK[y][v].j;','uint32_t l=LK[u][v].j,h=LE[u].j+LE[y].j;')
r('uint32_t ge=l+LK[y][d].j+LK[o][x].j,old=h+LK[o][d].j;','uint32_t ge=l+LK[y][d].j+LT[x][o].j,old=h+LE[o].j;')
r('unsigned sub=LK[i][x].j+LK[u][f].j+LK[t][v].j+LK[y][j].j;','unsigned sub=LE[i].j+LE[u].j+LE[t].j+LE[y].j;')
r('unsigned A=add+LK[k][x].j+LK[y][z].j,B0=sub+LK[k][z].j;','unsigned A=add+LT[x][k].j+LK[y][z].j,B0=sub+LE[k].j;')
r('  double p0=loss(a-1,a),p1=loss(b-1,b),p2=loss(c-1,c);','''  auto kept=[&](int i,int j){
   if(i<0||j==N)return 0.;
   int x=s.p[i];unsigned q=LE[x].j;
   return (res[x]+bid[s.p[j]]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  double p0=kept(a-1,a),p1=kept(b-1,b),p2=kept(c-1,c);''')
# heat bath
r('int l=s.at(a-1),h=s.at(b);\n auto value=','int l=s.at(a-1),h=s.at(b);\n auto worth=[&](uint32_t z){return int(z&524287)*s.invQG*.001-int(z>>19)*2.e-6;};\n auto value=')
r('double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k];','int o=i<0?N:i;\n  double z=worth(LT[x][o].j)+worth(LK[y][j<0?N:j].j)-worth(LE[o].j)-alpha*s.PO[k]+beta0*s.PP[k];')
# --- maintenance
r(' void update(const State&s,const Move&m,int diff){\n','static void relink(const State&s,int a,int c);\n void update(const State&s,const Move&m,int diff){\n  ::relink(s,m.a,m.c);\n')
r('static void relink(const State&s,int a,int c);\n void update','void update')
r('struct WindowPenalty{\n','static void relink(const State&,int,int);\nstruct WindowPenalty{\n')
r(' if(w.freeAll){applyMove(s,m);return;}\n',''' auto hook=[&]{
  int k=m.a,t=m.a+m.c+1-m.b,u=k?s.p[k-1]:N;
  LE[u]=LK[u][s.p[k]];u=s.p[t-1];LE[u]=LK[u][s.p[t]];
  u=s.p[m.c];LE[u]=LK[u][m.c+1<N?s.p[m.c+1]:N];
 };
 if(w.freeAll){applyMove(s,m);hook();return;}
''')
r(' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n}\nstruct Chronicle{',' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();hook();\n}\nstruct Chronicle{')
r('{s=keep;w=tab;}else chosen=moved;','{s=keep;w=tab;relink(s,0,N);}else chosen=moved;')
r('''      win.total=0;
      win.init(s);
     }''','''      win.total=0;
      win.init(s);
     }
     relink(s,0,N);''')
r('mirror(s,win,shortlist);chronicle.index();','mirror(s,win,shortlist);relink(s,0,N);chronicle.index();')
r('  win.total=0;\n  offerBest(s);\n }\n ;','  win.total=0;\n  offerBest(s);relink(s,0,N);\n }\n ;')
r('''   if(!feasibleMove(s,m))continue;
   applyMove(s,m);
  }

  accepted++;''','''   if(!feasibleMove(s,m))continue;
   applyMove(s,m);relink(s,m.a,m.c);
  }

  accepted++;''')
r(' bool soft=mainPass&&shortlist&&s.cost<=B;\n',' bool soft=mainPass&&shortlist&&s.cost<=B;\n relink(s,0,N);\n')
# --- chain step
r('  uint32_t e=LK[x][y].j;\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];','  uint32_t e=LE[x].j;\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];')
i=s.index('  int z0=0,len=1;\n  int a0=s.p[g-1]'); j=s.index('  if(more.b){\n')
s=s[:i]+'''  const int a0=s.p[g-1],b0=s.p[g];const Link held=LE[a0];
  Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);
  tc=reply.entries(s,g,options,tc);
  // Price every continuation in one pass without early exits. A pair of
  // cuts fixes two links and a linear form of the bill. Only a third cut
  // that could still beat the starting bound reaches the ordered checks.
  struct Pair{int i,j,a,b,xi,yi,xj,yj;uint32_t one,two;float p,q,r;ll po,pp,O2,P2;const Link*x,*y;};
  struct Cand{Pair*q;int k,L,C,D,dg,de;ll dC;double rem,bonus;} list[128];
  Pair pairs[80];int np=0,nl=0;
  const int*P=s.p.data();const ll*PO=s.PO.data(),*PP=s.PP.data();
  const double unitG=s.invQG,floor0=bound,room0=relief.strength?.72*scal:0.;
  const bool eased=relief.strength,debt=w.total;
  auto pair=[&](int i,int j)->Pair*{
   if(i==j||i==j+1)return 0;
   Pair&q=pairs[np++];q.i=i;q.j=j;q.a=min(i,j);q.b=max(i,j);
   Link A,B;
   if(i==g){
    q.xi=a0;q.yi=b0;q.xj=j?P[j-1]:N;q.yj=P[j];
    A=LK[a0][q.yj];B=LE[q.xj];q.q=held.r;q.r=B.r;
   }else{
    q.xj=a0;q.yj=b0;q.xi=P[i-1];q.yi=i==N?N:P[i];
    A=LT[b0][q.xi];B=LE[q.xi];q.q=B.r;q.r=held.r;
   }
   q.one=A.j;q.p=A.r;q.two=held.j+B.j;
   q.x=LK[q.xj];q.y=LT[q.yi];
   q.po=PO[i];q.pp=PP[i];q.O2=PO[j]-q.po;q.P2=PP[j]-q.pp;
   return &q;
  };
  auto price3=[&](Pair*q,int k){
   int L=min(q->a,k),D=max(q->b,k),C=q->a+q->b+k-L-D;
   int xk=k?P[k-1]:N,yk=k<N?P[k]:N;
   const Link X=q->x[yk],Y=q->y[xk],Z=LE[xk];
   uint32_t up=q->one+X.j+Y.j,dn=q->two+Z.j;
   int dg=int(up&524287)-int(dn&524287),de=int(up>>19)-int(dn>>19);
   ll dC=(PO[k]-q->po)*q->P2-(PP[k]-q->pp)*q->O2;
   double rem=room+dg*.001*unitG-.000002*de-dC*price*INV_B;
   double bonus=eased?double(q->p+X.r+Y.r-q->q-q->r-Z.r):0.;
   double lift=debt?pressure*(w.prefix[D]-w.prefix[L]):0.;
   bool ok=(k!=q->a)&(k!=q->b)&!((L==m.a)&(D-1==m.c)&(C==cuts[1]));
   ok&=w.freeAll|((w.HIK[L]+D-C<=8)&(w.LOK[C]+C-L<=8));
   ok&=(rem+lift+room0>floor0)&(rem+bonus+lift>floor0);
   list[nl]={q,k,L,C,D,dg,de,dC,rem+bonus,bonus};
   nl+=ok;
  };
  for(int t=tc;t--;){Pair*q=pair(options[t].i,options[t].j);if(q)price3(q,options[t].k);}
  Pair*part[16];
  for(int t=0,z0=0,len=1;t<trials;t+=2){
   if(len==1){
    int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;
    part[z0]=z<limit?pair(g,s.pos[PREF[u*24+z]&65535]):pair(s.pos[invQ[v][z-limit]]+1,g);
   }
   Pair*q=part[z0];int gap=len;
   if(++z0==span)z0=0,++len;
   if(!q)continue;
   const int a=q->a,b=q->b;const bool back=q->i>q->j;
   price3(q,back?max(a+1,b-gap):max(0,a-gap));
   price3(q,back?min(b-1,a+gap):min(N,b+gap));
  }
  for(int t=0;t<nl;t++){
   const Cand&e=list[t];
   const int k=e.k,L=e.L,D=e.D,C=e.C;
   const double rem=e.rem;
   int d=debt?w.prefix[D]-w.prefix[L]:0;
   if(rem-e.bonus+pressure*d+room0<=bound||rem+pressure*d<=bound)continue;
   Move h;h.a=L;h.b=C;h.c=D-1;h.dGi=e.dg;h.dEi=e.de;h.dC=e.dC;
   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});
   if(p==w.forbidden||rem<=pressure*p+bound)continue;
   double val=room+deltaF(s,h,1,price)+e.bonus;
   double gain=val-pressure*p;
   if(gain<=bound)continue;
   // Equal triples can be distinct routes. Pruning here is heuristic.
   array<ll,3> key{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};
   int ix=depth;while(ix<=prevDepth&&oldKey[ix]!=key)ix++;
   if(ix<=prevDepth)continue;
   if(gain>0){
    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;
    // Complete the exchange first. Re-open the weakest surviving edge
    // only for an improving continuation. The original Metropolis draw
    // is spent. The window charge of this move is already accounted for.
    auto trial=reply.record(s,h,g);
    if(depth&&extraSteps){
     --extraSteps;
     if(chainStep(s,w,h,p*pressure,price,pressure,depth-1)){
      reply.write(trial);return true;
     }
    }
    reply.write(trial);turn(s,w,h,p);return true;
   }
   // Treat one transition as provisional. Compare it with the price
   // of freeing both endpoints. This credit orders partial routes only.
   const Pair&q=*e.q;
   int xk=k?P[k-1]:N,yk=k<N?P[k]:N;
   auto weak=[&](int x,int y,uint32_t e){
    if(x==N||y==N)return 0.;
    double q=res[x]+bid[y];
    return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);
   };
   double opt=max({weak(q.xi,q.yj,q.one),weak(q.xj,yk,q.x[yk].j),weak(xk,q.yi,q.y[xk].j)});
   gain+=min(ceiling,weightR*opt);
   if(gain<=(branch?second:best))continue;
   int x=s.p[L],y=s.p[D-1];
   if(tick-dead[x][y]<timeoutR)gain-=caution*scal;
   if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;
   // Pass the uncredited score down. If the next step fails,
   // the inverse rotation will undo all of these changes.
   if(gain>best){
    if(branch)backup=more,second=best,credit=remain;
    best=gain;more=h;remain=val;arg1=x;arg2=y;
   }else if(h.a!=more.a||h.b!=more.b||h.c!=more.c){
    backup=h;second=gain;credit=val;
   }
   bound=max(bound,(branch?second:best)-ceiling);
  }
'''+s[j:]
open('v1.cpp','w').write(s)

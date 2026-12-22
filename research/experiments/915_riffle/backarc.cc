// Make a backward link by replacing A B C D with B D A C.
static bool backarc(State&s,WindowPenalty&w,RNG&r,int u,int v,double invT,double price,double pressure){
 int a=s.pos[v],d=s.pos[u]+1;
 int l=r.range(2)?coalFwd[v]:1+r.range(LENGTH),q=r.range(2)?coalBwd[u]:1+r.range(LENGTH);
 int b=a+l,c=d-q;
 if(b+2>c||a==d-1||!l||!q)return false;
 int low=max({b+1,lo[u]+l-q+1-5,lo[v]+l-q-5});
 int high=min({c-1,hi[u]+l-q+1+5,hi[v]+l-q+5});
 if(low>high)return false;
 ll L=s.PO[b]-s.PO[a],P=s.PP[b]-s.PP[a],R=s.PO[d]-s.PO[c],Q=s.PP[d]-s.PP[c];
 int x=s.p[c],y=s.p[b-1],i=a?s.p[a-1]:N,j=d==N?N:s.p[d],f=s.p[b],t=s.p[c-1];
 unsigned add=junction[i][f]+junction[t][j]+junction[u][v];
 unsigned sub=junction[i][v]+junction[y][f]+junction[t][x]+junction[u][j];
 double best=0;
 int pos=-1,diff=0;
 Move chosen;
 for(int h=low;h<=high;h++){
  int k=s.p[h-1],z=s.p[h];
  unsigned A=add+junction[k][x]+junction[y][z],B0=sub+junction[k][z];
  Move m;m.a=a;m.b=b;m.c=d-1;
  m.dGi=int(A&524287)-int(B0&524287);m.dEi=int(A>>19)-int(B0>>19);
  m.dC=(s.PO[h]-s.PO[b]+R)*P-(s.PP[h]-s.PP[b]+Q)*L+(s.PP[c]-s.PP[h])*R-(s.PO[c]-s.PO[h])*Q;
  double gain=deltaF(s,m,1,price)+coins[r.next()&4095]*HEAT/invT;
  int p=-w.before(m);
  auto reject=[&](int o){return gain-pressure*o<=best;};
  if(reject(p))continue;
  if(!w.freeAll&&(!w.run(a,b-1,h-b+q,p,reject)||!w.run(c,d-1,h-l-c,p,reject)||!w.run(b,h-1,-l,p,reject)||!w.run(h,c-1,q,p,reject)))continue;
  bool ok=true;
  for(int e=a;e<b&&ok;e++)for(int j:succ[s.p[e]]){
   int z=s.pos[j];if((z>=b&&z<h)||(z>=c&&z<d)){ok=false;break;}
  }
  for(int e=c;e<d&&ok;e++)for(int j:pred[s.p[e]])if(s.pos[j]>=h&&s.pos[j]<c){ok=false;break;}
  if(ok)best=gain-pressure*p,pos=h,chosen=m,diff=p;
 }
 if(pos<0)return false;
 auto path=s.p;int k=a;
 for(auto [i,j]:{pair{b,pos},pair{c,d},pair{a,b},pair{pos,c}})for(int t=i;t<j;t++)path[k++]=s.p[t];
 State fresh;fresh.init(path);
 // CHECK
 s=std::move(fresh);w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
 w.total=w.prefix[N];if(!w.total)offerBest(s);
 return true;
}

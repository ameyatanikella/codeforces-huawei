// Follow an alternating cycle of incumbent and archived edges. Closing
// an odd prefix can give a connected route even if the full exchange
// would make disconnected cycles. Every piece keeps its internal order.
static bool lap(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 if(!recent.count)return false;
 int t=r.range(recent.count),u=r.range(N);
 if(na&&r.range(2))u=active[r.range(na)];
 int c[18],n=1;
 c[0]=s.pos[u]+1;
 auto next=[&](int k){return k<N?s.p[k]:N;};
 auto link=[&](int a,int b){return junction[s.p[a-1]][next(b)];};
 int dg=0,de=0;
 double coin=coins[r.next()&4095]/invT;
 while(n<17){
  int a=c[n-1],z=recent.next[s.p[a-1]][t];
  int b=z<0?N:s.pos[z];
  if(b==c[0]||b==0)return false;
  auto add=[&](int i,int j,int&g,int&e){
   auto x=link(i,j),y=link(i,i);
   g+=int(x&524287)-int(y&524287);
   e+=int(x>>19)-int(y>>19);
  };
  add(a,b,dg,de);
  c[n++]=b;
  if(!(n&1))continue;
  Move m;m.dGi=dg;m.dEi=de;
  add(b,c[0],m.dGi,m.dEi);
  int k=min_element(c,c+n)-c;
  int at=m.a=c[k],L[18],H[18];
  ll ctx=s.PO[at];
  bool ok=true;
  for(int i=0;i<n-1;i++){
   int l=c[(k+1)%n],h=N+1;
   for(int j=0;j<n;j++)if(c[j]>l&&c[j]<h)h=c[j],k=j;
   if(h>N){ok=false;break;}
   L[i]=l;H[i]=h;
   m.dC+=(ctx-s.PO[l])*(s.PP[h]-s.PP[l]);
   ctx+=s.PO[h]-s.PO[l];
  }
  if(!ok)continue;
  m.c=*max_element(c,c+n)-1;
  double credit=deltaF(s,m,1,price)+coin;
  int diff=-w.before(m);
  if(credit<=pressure*diff)continue;
  auto cutoff=[&](int q){return credit<=pressure*q;};
  int tmp[505],where[505];
  for(int i=0;i<n-1&&ok;i++){
   int l=L[i],h=H[i];
   if(!w.freeAll&&!w.run(l,h-1,at-l,diff,cutoff)){ok=false;break;}
   for(int j=l;j<h;j++)tmp[at]=s.p[j],where[s.p[j]]=at++;
  }
  if(!ok||credit<=pressure*diff)continue;
  for(int i=m.a;i<at&&ok;i++)for(int v:pred[tmp[i]]){
   int pos=s.pos[v];
   if(pos>=m.a&&pos<at&&where[v]>=i){ok=false;break;}
  }
  if(!ok)continue;
  copy(tmp+m.a,tmp+at,s.p.begin()+m.a);
  s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,diff);if(!w.total)offerBest(s);
  return true;
 }
 return false;
}

// Eject [c,d) to gap k, and replace it with [a,b). No overlap or touching cuts.
struct Chain {
 int a,b,c,d,k;
 Move m;
 bool delta(const State&s){
  if(min(a,c)<0||max(b,d)>N||!(b<c||d<a)||k<0||k>N||(a<=k&&k<=b)||(c<=k&&k<=d))return false;
  int ha=s.at(a-1),ta=s.p[b-1],hc=s.at(c-1),tc=s.p[d-1],hk=s.at(k-1);
  int x=s.p[a],y=s.p[c],r=s.at(b),t=s.at(d),v=s.at(k);
  auto part=[&](int a,int b,int p,int q){
   uint32_t f=sr(a,b),g=sr(p,q);
   m.dGi+=int(f&131071)-int(g&131071);
   m.dEi+=int(f>>17)-int(g>>17);
  };
  part(ha,r,ha,x);part(hc,x,hc,y);part(ta,t,ta,r);part(hk,y,hk,v);part(tc,v,tc,t);
  ll ox=s.PO[b]-s.PO[a],px=s.PP[b]-s.PP[a],oy=s.PO[d]-s.PO[c],py=s.PP[d]-s.PP[c];
  int j=a<c?c:d,h=(a<k&&k<c)-(c<k&&k<a);
  m.dC=(s.PO[k]-s.PO[c])*py-(s.PP[k]-s.PP[c])*oy+(s.PO[j]-s.PO[a]+h*oy)*px-(s.PP[j]-s.PP[a]+h*py)*ox;
  m.a=min({a,c,k});m.c=max({b,d,k})-1;
  return true;
 }
 bool shift(State&s,WindowPenalty&w,bool soft,double room,double pressure){
  int q[505],p[505],l=m.a,r=m.c,j=l;
  for(int i=l;i<=r+1;++i){
   if(i==k)for(int t=c;t<d;++t)q[j++]=s.p[t];
   if(i==c)for(int t=a;t<b;++t)q[j++]=s.p[t];
   if(i<=r&&(i<a||i>=b)&&(i<c||i>=d))q[j++]=s.p[i];
  }
  int change=soft?-w.before(m):0;
  for(int i=l;i<=r;++i){
   int u=q[i];p[u]=i;
   int d=WindowPenalty::distance(u,i);
   if(d>(soft?8:0))return false;
   if(soft)change+=d*w.multiplier[u];
  }
  if(room<change*pressure)return false;
  auto pos=[&](int v){int z=s.pos[v];return z>=l&&z<=r?p[v]:z;};
  for(int i=min(a,c);i<max(d,b);++i)if((i>=a&&i<b)||(i>=c&&i<d)){
   int u=s.p[i];
   for(int v:succ[u])if(pos(v)<=p[u])return false;
   for(int v:pred[u])if(pos(v)>=p[u])return false;
  }
  copy(q+l,q+r+1,s.p.begin()+l);
  s.rebuild(l,r);s.Gi+=m.dGi;s.Ei+=m.dEi;s.cost+=m.dC;s.syncGE();
  if(soft)w.update(s,m,change);
  return true;
 }
 bool pick(const State&s,RNG&g,int lim,int rad){
  int u=g.range(N);
  if(BADN&&g.range(3)==0)u=BADA[g.range(BADN)];
  auto dest=[&](int v){
   if(recent.count==16&&g.range(4)==0){
    int t=recent.next[v][g.range(16)];if(t>=0)return s.pos[t];
   }
   if(!PREFN[v])return g.range(N);
   return s.pos[PREF[v*24+g.range(1+g.range(min(PREFN[v],12)))]&65535];
  };
  int i=s.pos[u]+1,j=dest(u);
  int x=1+g.range(lim),y=g.range(2)?x:1+g.range(lim);
  if(g.range(2)){a=j;b=a+x;c=i;d=c+y;}else{b=i;a=b-x;d=j;c=d-y;}
  if(min(a,c)<0||max(b,d)>N||!(b<c||d<a))return false;
  k=dest(s.p[d-1]);
  if(rad&&g.range(2))k=a+g.range(2*rad+1)-rad;
  return delta(s);
 }
};

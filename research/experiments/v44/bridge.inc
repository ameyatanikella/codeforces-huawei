// U ends at u, V starts at v. Close both original gaps, then place
// U V together at a third gap. Five old and five new joins participate.
static bool bridge(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int u=r.range(N);
 if(BADN&&r.range(16)<BIAS)u=BADA[r.range(BADN)];
 if(!PREFN[u])return false;
 int v=PREF[24*u+r.range(1+r.range(min(PREFN[u],ROWS)))]&65535;
 int b=s.pos[u]+1,c=s.pos[v];
 if(b==c||b==c+1)return false;
 auto id=[&](int k){return unsigned(k)<unsigned(N)?s.p[k]:N;};
 int x=id(b),y=id(c-1);
 double scale=.001*s.invQG,coin=coins[r.range(4096)]/invT;
 int seed=r.range(65536);
 double best=-1e20;
 Move h;int ba=0,bd=0,bk=-1;
 for(int i=1;i<=min(b,LEN+1);++i){
  int a=b-(i>LEN?coalBwd[u]:i);
  if(a<0||(i>LEN&&b-a<=LEN))continue;
  int l=s.p[a],p=id(a-1);
  ll o=s.PO[b]-s.PO[a],e=s.PP[b]-s.PP[a];
  for(int j=1;j<=min(N-c,LEN+1);++j){
   int d=c+(j>LEN?coalFwd[v]:j);
   if(d>N||(j>LEN&&d-c<=LEN)||!(d<a||b<c))continue;
   int z=s.p[d-1],q=id(d);
   ll f=s.PO[d]-s.PO[c],g=s.PP[d]-s.PP[c];
   ll val=f*e-o*g;
   ll fixed=o*s.PP[a]-e*s.PO[a]+f*s.PP[c]-g*s.PO[c];
   unsigned old=junction[p][l]+junction[u][x]+junction[y][v]+junction[z][q],now=junction[p][x]+junction[y][q]+junction[u][v];
   auto consider=[&](int k){
    if((k>=a&&k<=b)||(k>=c&&k<=d))return;
    int at=k-(k>b?b-a:0)-(k>d?d-c:0)+b-a;
    if(WindowPenalty::distance(u,at-1)>8||WindowPenalty::distance(v,at)>8)return;
    int t=id(k-1),n=id(k);
    unsigned A=now+junction[t][l]+junction[z][n],B0=old+junction[t][n];
    int gain=int(A&524287)-int(B0&524287),risk=int(A>>19)-int(B0>>19);
    ll dc=fixed+s.PO[k]*(e+g)-s.PP[k]*(o+f);
    if((a<c)!=((k<a)!=(k<c)))dc-=val;
    double raw=gain*scale-risk*.000002-dc*price*INV_B;
    seed=(seed+1391)&65535;
    if(raw+coin+w.total*pressure<=-1e-11)return;
    double rank=raw+NOISE*shock[seed]/invT;
    if(rank>best){best=rank;ba=a;bd=d;bk=k;h.dC=dc;h.dGi=gain;h.dEi=risk;}
   };
   for(int t=0;t<min(nr[l],K);++t)consider(s.pos[invQ[l][t]]+1);
   for(int t=0;t<min(PREFN[z],K);++t)consider(s.pos[PREF[24*z+t]&65535]);
   if(NEAR){if(a>0)consider(a-1);if(d<N)consider(d+1);}
  }
 }
 if(bk<0)return false;
 int a=ba,d=bd,k=bk;
 h.a=min({a,c,k});h.c=max({b,d,k})-1;
 double room=coin+deltaF(s,h,1,price);
 int out[505],pos[505],t=h.a;
 for(int j=h.a;j<=h.c+1;j++){
  if(j==k){
   for(int i=a;i<b;i++)out[t++]=s.p[i];
   for(int i=c;i<d;i++)out[t++]=s.p[i];
  }
  if(j<=h.c&&(j<a||j>=b)&&(j<c||j>=d))out[t++]=s.p[j];
 }
 int diff=-w.before(h);
 for(int i=h.a;i<=h.c;i++){
  int u=out[i],slack=WindowPenalty::distance(u,i);
  if(slack>8)return false;
  diff+=w.multiplier[u]*slack;
  pos[u]=i;
 }
 if(room<=diff*pressure)return false;
 auto loc=[&](int v){int i=s.pos[v];return i<h.a||i>h.c?i:pos[v];};
 for(int side=0;side<2;side++)for(int i=side?c:a;i<(side?d:b);i++){
  int u=s.p[i];
  for(int v:pred[u])if(loc(v)>pos[u])return false;
  for(int v:succ[u])if(loc(v)<pos[u])return false;
 }
 copy(out+h.a,out+h.c+1,s.p.begin()+h.a);
 s.rebuild(h.a,h.c);s.cost+=h.dC;s.Gi+=h.dGi;s.Ei+=h.dEi;s.syncGE();
 w.update(s,h,diff);
 return true;
}

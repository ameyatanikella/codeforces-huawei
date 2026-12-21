// A three-cycle of equally long pieces with a fixed gap between them.
// Only these slots change. The mixed terms in the bill depend on which
// of the three pieces came first, including when the third one is inside.
static bool circuit(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int u=BADN&&r.range(2)?BADA[r.range(BADN)]:r.range(N);
 if(!PREFN[u])return false;
 int a=s.pos[u]+1,b=s.pos[PREF[24*u+r.range(min(stepK,PREFN[u]))]&65535];
 int h=min(N-max(a,b),r.range(2)?1:coalFwd[s.p[b]]);
 if(h<=0||abs(a-b)<=h)return false;
 auto penalty=[&](int i,int j){
  int z=0;
  if(!w.freeAll)for(int k=0;k<h;k++){
   int v=s.p[j+k],q=w.distance(v,i+k);
   if(q>8)return w.forbidden;
   z+=q*w.multiplier[v]-w.D[i+k];
  }
  return z;
 };
 int diff=penalty(a,b);if(diff==w.forbidden)return false;
 auto po=[&](int i){return s.PO[i+h]-s.PO[i];};
 auto pp=[&](int i){return s.PP[i+h]-s.PP[i];};
 auto bill=[&](int i,int j){return s.PO[i]*(pp(j)-pp(i))-s.PP[i+h]*(po(j)-po(i));};
 // Use the packed junctions with room for the sum of two gains.
 auto raw=[&](int i,int j){
  int x=i?s.p[i-1]:N,y=i+h<N?s.p[i+h]:N;
  return junction[x][s.p[j]]+junction[s.p[j+h-1]][y];
 };
 auto gain=[&](uint32_t x){return int(x&524287);};
 auto loss=[&](uint32_t x){return int(x>>19);};
 uint32_t A=raw(a,b),B0=raw(a,a),C0=raw(b,b);
 int gg=gain(A)-gain(B0)-gain(C0),ee=loss(A)-loss(B0)-loss(C0);
 ll f=bill(a,b),x=po(b)-po(a),y=pp(b)-pp(a);
 double room=coins[r.next()&4095]/invT,high=0;
 Move m;m.a=N;
 int l=0,end=N-h;
 for(int i=0;i<h;i++){
  l=max(l,lo[s.p[a+i]]-8-i);end=min(end,hi[s.p[a+i]]+8-i);
 }
 for(int c=l;c<=end;c++){
  if(abs(a-c)<=h||abs(b-c)<=h||w.distance(s.p[c],b)>8)continue;
  uint32_t g=raw(b,c),t=raw(c,a),z=raw(c,c);
  int dg=gg+gain(g)+gain(t)-gain(z),de=ee+loss(g)+loss(t)-loss(z);
  ll X=po(c)-po(b),Y=pp(c)-pp(b);
  ll dc=f+bill(b,c)+bill(c,a)+(a<b?x*Y:X*y)
        +(a<c?x*(-y-Y):(-x-X)*y)+(b<c?X*(-y-Y):(-x-X)*Y);
  if(s.cost+dc>B)continue;
  double cut=room-price*INV_B*dc-2e-6*de;
  if(cut+dg*.001*s.invQG+pressure*w.total<=high)continue;
  int q=penalty(b,c),p=penalty(c,a);if(max(q,p)==w.forbidden)continue;
  int pay=diff+q+p;
  double val=cut+dlogqFast(s.G,s.invQG,dg*.001)-pressure*pay;
  if(val<=high)continue;
  high=val;m.a=c;m.j=pay;m.dC=dc;m.dGi=dg;m.dEi=de;
 }
 if(m.a==N)return false;
 int c=m.a;
 auto pos=[&](int v){
  int i=s.pos[v];return i>=a&&i<a+h?i+c-a:i>=b&&i<b+h?i+a-b:i>=c&&i<c+h?i+b-c:i;
 };
 for(int j:{a,b,c})for(int i=j;i<j+h;i++){
  int v=s.p[i],k=pos(v);
  for(int z:pred[v])if(pos(z)>=k)return false;
  for(int z:succ[v])if(pos(z)<=k)return false;
 }
 for(int i=0;i<h;i++){swap(s.p[a+i],s.p[b+i]);swap(s.p[b+i],s.p[c+i]);}
 m.a=min({a,b,c});m.c=max({a,b,c})+h-1;
 s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
 w.update(s,m,m.j);if(!w.total)offerBest(s);
 return true;
}

// A rejected block rotation may open a profitable seam for a second
// rotation. Evaluate both with one thermal threshold, then undo the
// first exchange exactly if the pair does not pay for its changes.
static int nextK,stepK;
static long retryCnt,retryOK;
static bool pairStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,RNG&r){
 int old=w.before(m);
 auto no=[](int){return false;};
 if(!precedenceBlock(s,m))return false;
 int v=w.delta(s,m,old,no);
 if(v==w.forbidden)return false;
 applyMove(s,m);w.update(s,m,v);room-=v*pressure;
 int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};
 int g=-1;double low=1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  double z=sv(x,y)*s.invQG-.002*rv(x,y);
  if(z<low)g=k,low=z;
 }
 ++retryCnt;
 if(g>0){
  int u=s.p[g-1];int limit=min(PREFN[u],stepK);
  for(int t=0;t<nextK&&limit;++t){
   int e=PREF[u*24+(t/2)%limit],j=s.pos[e&65535];
   if(j==g||j==g-1)continue;
   bool side=bool((e>>17)^(t&1));int len=t>=2*limit?1+r.range(6):1+r.range(3);
   int a=min(g,j),b=max(g,j),k;
   if(g>j)k=side?min(b-1,a+len):max(a+1,b-len);
   else k=side?min(N,b+len):max(0,a-len);
   if(k==a||k==b)continue;
   Move h;h.a=min(a,k);h.c=max(b,k)-1;h.b=a+b+k-h.a-h.c-1;
   if(h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;
   deltaBlock(s,h);
   double rem=room+deltaF(s,h,1,price);
   int d=w.before(h);
   if(rem+pressure*d<=0)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p||!precedenceBlock(s,h))continue;
   applyMove(s,h);w.update(s,h,p);retryOK++;return true;
  }
 }
 Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;
 applyMove(s,inv);w.update(s,inv,-v);return false;
}

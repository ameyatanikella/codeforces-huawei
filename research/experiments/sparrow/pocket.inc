// Carry one unattached interval. The reduced order of the other jobs
// always satisfies every precedence whose endpoints are still present.
// The carried interval is billed at the front, with its internal arcs
// present but no arc to the rest of the order. A transfer changes this
// canonical order from X A Y B to Y A X B. Lengths need not agree.
struct Pocket{
 CONFIG
 RNG r{91484373};
 double used=0.;
 AUDIT_FIELDS
 int seq[505],pos[505],tmp[505],ans[505];
 int left[505],right[505];bool installed[505];
 int n=0,h=0;
 static constexpr int inf=400000;
 int dist(WindowPenalty&w,int v,int k){
  int d=w.distance(v,k);
  return d>8?inf:d*w.multiplier[v];
 }
 void chain(State&s,WindowPenalty&w,double invT,double price,double pressure,int start){
  ROOT
  int maxlen=mode&8?6:mode&16?2:4;
  int maxdepth=mode&4?0:mode&2?2:mode&4096?9:5;
  int first=start>=0?start:r.range(N);
  if(start<0&&BADN&&r.range(2))first=(s.pos[BADA[r.range(BADN)]]+1)%N;
  h=min(N-first,r.range(2)?min(maxlen,coalFwd[s.p[first]]):1+r.range(maxlen));
  if(h==N||h<1)return;
  fill_n(installed,N,false);
  ll H=s.PO[first+h]-s.PO[first],P=s.PP[first+h]-s.PP[first];
  for(int j=0;j<N;j++)seq[j]=s.p[j<h?first+j:j>=first+h?j:j-h];
  auto at=[&](int k){return k<0||k>=N?N:seq[k];};
  auto edge=[&](int i,int j){return junction[at(i)][at(j)];};
  Move carried;
  double bonus=0;
  auto push=[&](Move&c,unsigned a,unsigned b){
   c.dGi+=int(a&524287)-int(b&524287);
   c.dEi+=int(a>>19)-int(b>>19);
  };
  carried.dC=H*s.PP[first]-P*s.PO[first];
  int u=first?s.p[first-1]:N,v=first+h==N?N:s.p[first+h];
  push(carried,junction[u][v],junction[u][seq[0]]+junction[seq[h-1]][v]);
  auto save=[&](int a,int b)->double{
   return relief.strength&&(mode&32)?relief.rebate[a][b]:0.;
  };
  bonus=save(u,v)-save(u,seq[0])-save(seq[h-1],v);
  double key=-1e60,best=0,gift=(mode&64)?0.:coins[r.next()&4095]/invT;
  int winner=-1;
  Move out;int debt=0;
  for(int dep=0;dep<=maxdepth;dep++){
   n=N-h;
   for(int k=0;k<N;k++)pos[seq[k]]=k-h;
   int L=-1,R=n;
   for(int k=0;k<h;k++){
    for(int x:pred[seq[k]])L=max(L,pos[x]);
    for(int x:succ[seq[k]])if(pos[x]>=0)R=min(R,pos[x]);
   }
   CHECK_PARTIAL
   if(L>=R+maxlen)break;
   left[0]=right[n]=0;
   if(!w.freeAll){
    for(int j=0;j<n;j++)left[j+1]=left[j]+dist(w,seq[h+j],j);
    for(int j=n-1;j>=0;j--)right[j]=right[j+1]+dist(w,seq[h+j],j+h);
   }
   int firstH=seq[0],lastH=seq[h-1],pick=-1,amount=0;
   Move take;double refund=0;
   ll po=0,pp=0,newH=0,newP=0;
   key=-1e60;
   for(int j=0;j<=R;j++){
    int l=j?seq[h+j-1]:N,k=h+j;
    int d=0;
    if(!w.freeAll)for(int e=0;e<h;e++)d+=dist(w,seq[e],j+e);
    double slope=s.invQG*.001;
    ll Y=0,T=0;
    for(int g=0;g<=min(n-j,dep==maxdepth?0:maxlen);g++){
     if(g){
      int y=seq[k+g-1];
      if(installed[y])break;
      Y+=O[y];T+=PIN[y];
     }
     if(j+g<=L)continue;
     if(g&&(mode&128)&&g!=h)continue;
     if(!g&&!dep&&j==first)continue;
     int z=at(k+g),b=g?seq[k]:z,e=g?seq[k+g-1]:l;
     unsigned old=junction[l][b]+(g?junction[e][z]:0u);
     unsigned add=junction[l][firstH]+junction[lastH][z];
     Move m=carried;
     push(m,add,old);
     m.dC+=(Y+po)*P-(T+pp)*H+Y*pp-T*po;
     int cost=w.freeAll?0:left[j]+right[j+g]+d;
     double reward=bonus+save(l,firstH)+save(lastH,z)-save(l,b)-(g?save(e,z):0.);
     PROBE
     if(!g){
      if(cost>=inf||s.cost+m.dC>B)continue;
      int dif=cost-w.total;
      double z0=m.dGi*slope-m.dEi*2e-6-price*m.dC*INV_B+gift+reward-dif*pressure;
      if(z0<=best||tide.avoid(s,m,z0))continue;
      double val=deltaF(s,m,1,price)+gift+reward-dif*pressure;
      if(val<=best)continue;
      best=val;winner=dep;out=m;debt=dif;
      copy(seq+h,seq+h+j,ans);copy(seq,seq+h,ans+j);copy(seq+h+j,seq+N,ans+j+h);
      CHECK_ANSWER
     }else{
      // Place the displaced piece at its old gap as a bill estimate.
      // Credit the still-missing incoming and outgoing choices.
      if(cost>=inf&&!(mode&256))continue;
      ll charge=m.dC-Y*pp+T*po;
      double trial=m.dGi*slope-m.dEi*2.e-6-price*charge*INV_B+reward;
      trial+=(mode&512?.6:1.)*(bid[b]+res[e]);
      trial-=pressure*min(cost,1600);
      if(mode&1024)trial+=.48/invT*shock[r.next()&65535];
      if(trial>key){
       key=trial;pick=j;amount=g;take=m;refund=reward;newH=Y;newP=T;
      }
     }
    }
    if(j<n){po+=O[seq[k]];pp+=PIN[seq[k]];}
   }
   if(pick<0||(winner>=0&&!(mode&2048)))break;
   for(int k=0;k<h;k++)installed[seq[k]]=true;
   copy_n(seq+h+pick,amount,tmp);
   copy_n(seq+h,pick,tmp+amount);
   copy_n(seq,h,tmp+amount+pick);
   copy_n(tmp,h+pick+amount,seq);
   carried=take;bonus=refund;h=amount;H=newH;P=newP;
  }
  if(winner<0)return;
  ACCEPT
  copy_n(ans,N,s.p.begin());s.rebuild(0,N-1);
  s.cost+=out.dC;s.Gi+=out.dGi;s.Ei+=out.dEi;s.syncGE();
  out.a=0;out.c=N-1;w.update(s,out,debt);
  tide.record(s);if(!w.total)offerBest(s);
  CHECK_RESULT
 }
 bool drive(State&s,WindowPenalty&w,double invT,double price,double pressure,double fraction,double end){
  if(!mode||fraction<.12||fraction>.959||used>fraction*end*((mode&8192)?.13:(mode&16384)?.022:.068))return false;
  double beg=elapsed();int old=tide.at;
  chain(s,w,invT,price,pressure,-1);
  used+=elapsed()-beg;
  return old!=tide.at;
 }
} pocket;

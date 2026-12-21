// Decide which side of a directed join travels. Each additional carried
// agent shifts across the same other block when the join is forward.
// When it is backward, the other block shrinks by one at every step.
static int thirdMode;
static bool survey(const State&s,const WindowPenalty&w,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 uint64_t a=r.next();
 int u=int((uint64_t(uint32_t(a))*N)>>32);
 if(int(a>>56&15)<activeP&&na)u=active[((a>>16&65535)*na)>>16];
 else if(!(a&3)&&BADN)u=BADA[((a>>16&65535)*BADN)>>16];
 int e=tableQ[u][a>>35&31],v=e&65535;
 if(int(a>>46&7)<oldP&&recent.count>=4){
  int id=(a>>56)*recent.count>>8;
  v=recent.next[u][id];
  if(v<0||s.at(s.pos[u]+1)==v)v=recent.next[u][recent.alternative(u,id,(a>>4)&255)];
  if(v<0)return false;
  e=v;
 }
 int i=s.pos[u]+1,j=s.pos[v];
 if(i==j||i==j+1)return false;
 bool forward=i<j;
 int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];
 double slope=s.invQG*.001;
 ll L=s.PO[j]-s.PO[i],P=s.PP[j]-s.PP[i];
 uint32_t c=junction[u][v],d=junction[u][x]+junction[y][v];
 double rebate=relief.rebate[u][v]-relief.rebate[u][x]-relief.rebate[y][v];
 auto loss=[&](int h,int k,uint32_t z){
  if(k==N||h==N)return 0.;
  return res[h]+bid[k]-(z&524287)*slope+(z>>19)*.000002;
 };
 double bonus=loss(u,v,c);
 double coin=coins[r.next()&4095]/invT;
 double peak=-(thirdMode&4?.26:.075)*scal;
 double maxRebate=(thirdMode&8?.32:.60)*scal;
 int kept=-1;
 bool first=e>>16&&(a>>40&3)?bool(e>>17):bool(a>>42&1);
 for(int side=0;side<=int((thirdMode&1)!=0);side++){
  bool right=side?!first:first;
  int maxlen=min(forward?(right?N-j:i):i-j-1,(thirdMode&2)?9:4);
  int fixed=abs(i-j);
  if(w.freeAll==false&&forward&&(right?w.LOK[j]+fixed:w.HIK[i-1]+fixed)>8)continue;
  double costP=INV_B*price;
  for(int len=1;len<=maxlen;len++){
   int k=right?j+len:i-len;
   int shift=forward?fixed:fixed-len;
   int t=right?k-1:k;
   if(!w.freeAll){
    int dist=right?w.LOK[t]+shift:w.HIK[t]+shift;
    if(dist>8){
     if(forward)break;
     continue;
    }
   }
   int o=k?s.p[k-1]:N,p=k<N?s.p[k]:N;
   unsigned z=junction[y][p],q=junction[o][x],f=c+z+q,h=d+junction[o][p];
   int dg=int(f&524287)-int(h&524287),de=int(f>>19)-int(h>>19);
   ll dc=(s.PO[k]-s.PO[i])*P-(s.PP[k]-s.PP[i])*L;
   if(s.cost+dc>B)continue;
   double delta=coin+dg*slope-de*.000002-dc*costP;
   if(relief.strength)delta+=rebate+relief.rebate[y][p]+relief.rebate[o][x]-relief.rebate[o][p];
   Move trial;trial.a=min({i,j,k});trial.c=max({i,j,k})-1;trial.b=i+j+k-trial.a-trial.c-1;
   int old=w.before(trial);
   if(delta+pressure*old+maxRebate<=min(0.,peak))continue;
   double credit=min(maxRebate,.72*max({0.,bonus,loss(y,p,z),loss(o,x,q)}));
   if(delta+credit+pressure*old<=min(0.,peak))continue;
   int diff=w.delta(s,trial,old,[&](int t){return delta+credit-pressure*t<=min(0.,peak);});
   if(diff==w.forbidden)continue;
   double gain=delta-pressure*diff;
   double rank=gain>=0?gain+scal:gain+credit;
   if(rank<=peak||!precedenceBlock(s,trial))continue;
   peak=rank;kept=k;carry=coin;m=trial;m.dGi=dg;m.dEi=de;m.dC=dc;
   if(gain>=0)return true;
  }
 }
 return kept!=-1;
}

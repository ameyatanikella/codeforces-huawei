// For each end of an arc, remember recent *changes* of its partner.
// A sampled score difference votes for entering partners and against
// departing partners. It is a noisy preference, never a score correction.
struct Wake{
 struct Choice{int v,seen,born;double reward;};
 struct Row{
  Choice set[12];int n=0,prev=-1;
  void note(int v,double y,int tick){
   if(v<0)return;
   int j=0;while(j<n&&set[j].v!=v)++j;
   Choice h={v,0,tick,0};
   if(j<n)h=set[j];else if(n<12)++n;
   for(int k=min(j,11);k>0;k--)set[k]=set[k-1];
   h.seen++;h.reward+=y;set[0]=h;
  }
  bool update(int v,double y,int tick){
   if(prev==v)return false;
   note(prev,-y,tick);note(v,y,tick);prev=v;
   return true;
  }
 } rows[2][505];
 int mode=0,period=2048,tick=0,limit=0,rule=0,share=0,which=0,pace=0;
 int u0=-1,v0=-1;
 double ema=0,avg=0,last=0,fraction=0;
 ll oldCost=0;int oldTotal=0;
 ll attempts=0,used=0,win=0,retained=0,changes=0,checks=0,duels=0;
 bool audit=false;
 void init(){
  mode=atoi(envs("MODE","0"));audit=(mode&4096)!=0;
  period=(mode&1)?512:(mode&2)?8192:2048;
  limit=(mode&4)?3:(mode&8)?12:6;
  rule=(mode>>4)&3;share=(mode&64)?16:(mode&128)?4:9;
  which=(mode>>8)&3;pace=(mode>>10)&3;
 }
 void observe(const State&s,long it,int total,double price,double pressure,double frac){
  fraction=frac;
  if((it&(period-1))||(mode&8192))return;
  double now=s.F(),err=now-last-(price-1)*(s.cost-oldCost)*INV_B-pressure*(total-oldTotal);
  last=now;oldCost=s.cost;oldTotal=total;
  if(!tick)err=0.;
  double y=tick>4?clamp((err-ema)/max(1.e-9,avg),-2.,2.):0.;
  avg+=.083*(abs(err-ema)-avg);ema+=.083*(err-ema);
  ++tick;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   changes+=rows[mirrored][u].update(s.at(i+1),y,tick);
   changes+=rows[!mirrored][u].update(s.at(i-1),y,tick);
  }
  if(audit){
   for(int u=0;u<N;u++)for(int side=0;side<2;side++){
    Row&h=rows[side][u];
    if(h.n>12||h.prev!=s.at(s.pos[u]+(side==mirrored?1:-1)))abort();
    if(h.prev>=0&&(rows[!side][h.prev].prev!=u||!h.n||h.set[0].v!=h.prev))abort();
    for(int j=0;j<h.n;j++){
     auto a=h.set[j];
     if(a.v<0||a.v>=N||a.v==u||a.seen<1||!isfinite(a.reward))abort();
     for(int k=0;k<j;k++)if(h.set[k].v==a.v)abort();
    }
    ++checks;
   }
  }
 }
 static double merit(const Choice&a){return a.reward/(a.seen+1.4);}
 int pick(int u,int live,uint64_t bits,bool fan){
  if(tick<5||(which==1&&fan)||(which==2&&!fan))return -1;
  if((pace==1&&fraction<.42)||(pace==2&&fraction>.58))return -1;
  ++attempts;
  if(int(bits>>5&15)>=share)return -1;
  auto&r=rows[mirrored][u];int n=min(limit,r.n);
  if(!n)return -1;
  int start=r.set[0].v==live;
  if(n<=start)return -1;
  auto take=[&](int shift){int j=start+int(((bits>>shift&255)*(n-start))>>8);return r.set[j].v==live?0:j;};
  int j=take(10),k=take(24);
  if(j!=k){
   ++duels;
   if((rule==1&&merit(r.set[k])>merit(r.set[j]))||
      (rule==2&&merit(r.set[k])<merit(r.set[j]))||
      (rule==3&&r.set[k].seen>r.set[j].seen))j=k;
  }
  u0=u;v0=r.set[j].v;used++;
  if(audit&&(v0==u||v0==live||v0<0||v0>=N))abort();
  return v0;
 }
 void record(const State&s){
  if(u0<0)return;
  win++;retained+=s.at(s.pos[u0]+1)==v0;
 }
 void report(long steps,long accepted){
  fprintf(stderr,"wake %d %ld %ld %d %lld %lld %lld %lld %lld %lld %lld\n",mode,steps,accepted,tick,attempts,used,duels,win,retained,changes,checks);
 }
} wake;

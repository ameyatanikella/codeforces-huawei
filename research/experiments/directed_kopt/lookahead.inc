// A bounded search tree over weak joins. Each open path is held on a
// stack and restored before trying its sibling. Remember the most
// promising payable prefix, even if it is internal to the tree.
struct LookAhead{
 int plan=0;
 bool explore=false;
 int slots=0,count=0,tokens=0;
 double best=0,first=0,rootDebt=0;
 int maxDepth=0;
 long calls=0,leaves=0,alternate=0,grown=0,accept=0,full=0,checked=0;
 struct Frame{Move m;int diff;Reply::Trial reply;};
 Frame stack[25],answer[25];
 void begin(unsigned k,int depth){
  explore=false;
  if(!plan||depth<=0)return;
  unsigned p=(k*0x6768989bu+tide.at*0x48e690adu)>>24;
  if(p>=(plan&1?256:plan&2?127:plan&4?24:62))return;
  if((plan&8192)&&!chronicle.active)return;
  if((plan&16384)&&chronicle.active)return;
  explore=true;
  count=0;slots=plan&8?32:plan&16?5:plan&32?15:9;
  tokens=plan&64?1:plan&128?7:3;
  best=-1.e100;first=0;rootDebt=0;
  ++calls;
 }
 void leaf(int lv,const State&s,Move h,int g,int diff,double gain,double pressure,const WindowPenalty&w){
  ++leaves;
  double merit=gain;
  if(plan&256)merit+=.017*scal*lv;
  if(plan&512)merit-=.012*scal*lv;
  if(plan&1024)merit-=min(pressure*(w.total+diff),.13*scal);
  if(plan&2048)merit-=rootDebt+relief.add(s,h);
  if(!count)first=merit;
  if(merit<=best)return;
  best=merit;count=lv+2;
  stack[lv+1]={h,diff,reply.record(s,h,g)};
  copy_n(stack,count,answer);
 }
 bool replay(State&s,WindowPenalty&w){
  explore=false;
  if(!count)return false;
  ++accept;
  alternate+=best>first+1.e-12;
  maxDepth=max(maxDepth,count);
  for(int i=0;i<count;i++){
   auto&f=answer[i];turn(s,w,f.m,f.diff);
  }
  for(int i=count-1;i>0;i--)reply.write(answer[i].reply);
  return true;
 }
 void verify(const State&s,const WindowPenalty&w){
  ++checked;
  int d=0;ll g=0,r=0;
  for(int i=0;i<N;i++){
   int v=s.p[i];if(s.pos[v]!=i)abort();
   for(int u:pred[v])if(s.pos[u]>=i)abort();
   int gap=w.distance(v,i);
   if(gap>8)abort();d+=gap*w.multiplier[v];
   if(w.total&&w.prefix[i+1]!=d)abort();
   if(i){uint32_t e=junction[s.p[i-1]][v];g+=e&524287;r+=e>>19;}
  }
  if(w.total!=d||s.cost>B||s.cost!=fullCost(s.p)||s.Gi!=g||r!=s.Ei)abort();
 }
} ahead;

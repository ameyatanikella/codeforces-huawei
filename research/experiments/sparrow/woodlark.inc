// Store retrieval evidence in original orientation. A row entry moves
// to the front on reappearance. Keep the last rank, support to the left,
// support to the right, the number of returns and the current dwell time.
 struct Choice{int v,prev,next,pos,returns,span;};
 struct Row{
  Choice q[10];int count=0,last=-2;
  void watch(int v,int prev,int next,int at){
   if(v<0){last=v;return;}
   if(v==last){
    q[0].span++;
    return;
   }
   int j=0;
   while(j<count&&q[j].v!=v)j++;
   Choice z={v,prev,next,at,1,1};
   if(j<count){z.returns+=q[j].returns;z.span+=q[j].span;}
   else if(count<10)count++;
   for(int k=min(j,9);k>0;--k)q[k]=q[k-1];
   q[0]=z;last=v;
  }
 } h[2][505];
 int tick=0;
 void observe(const State&s,long it,int,double,double,double){
  if(it&2047)return;
  tick++;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   h[mirrored][u].watch(s.at(i+1),s.at(i-1),s.at(i+2),i);
   h[!mirrored][u].watch(s.at(i-1),s.at(i+1),s.at(i-2),N-1-i);
  }
 }
 int choose(const State&s,int u,int pos,uint64_t x){
  if(tick<4||int((x>>5)&15)>=10)return -1;
  int live=s.at(pos+1);
  auto&r=h[mirrored][u];
  int sel=-1;
  double hi=-1e20;
  int k=r.count;
  for(int j=0;j<3&&k;j++){
   int p=j*13;
   auto q=r.q[((x>>p&1023)*k)>>10];
   if(q.v==live)continue;
   int t=s.pos[q.v];
   double support=(q.prev==s.at(pos-1))+(q.next==s.at(t+1));
   double dist=double(min(abs(q.pos-pos),abs(q.pos+1-t)))/N;
   double y=MERIT;
   if(y>hi)hi=y,sel=q.v;
  }
  return sel;
 }

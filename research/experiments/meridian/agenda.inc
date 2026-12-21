// Keep a stack of live joins affected by a successful rotation. Drain
// the newest first, checking both endpoints in the current permutation.
// Queued identifiers are hints only and never describe an actual move.
struct Agenda{
 int mode=0,limit=3,size=0;
 int jobs[505],where[505]{},next[505],popped[505],seen=0;
 bool on=false;
 void init(int m){mode=m;limit=m&1?1:m&2?8:3;}
 void reset(){size=0;fill_n(where,N,0);fill_n(popped,N,-1);}
 void add(const State&s,int at){
  if(at<=0||at>=N)return;
  int u=s.p[at-1],v=s.p[at];
  if(popped[u]==v&&(mode&4))return;
  next[u]=v;
  if(where[u]){
   int t=where[u]-1;
   jobs[t]=jobs[--size];where[jobs[t]]=t+1;
  }
  jobs[size++]=u;where[u]=size;
 }
 void note(const State&s,int at){
  if(!on||at<=0||at>=N)return;
  if(mode&8)add(s,at+1),add(s,at-1);
  if(mode&16){
   int u=s.p[at-1],v=s.p[at];
   if(nr[v])add(s,1+s.pos[invQ[v][seen%nr[v]]]);
   if(PREFN[u])add(s,s.pos[PREF[24*u+seen%PREFN[u]]&65535]);
   ++seen;
  }
  add(s,at);
 }
 void spent(const State&s,const Move&h){
  note(s,h.a);note(s,h.c+1);
  if(h.type==1)note(s,h.a+1),note(s,h.c);
  else{
   note(s,h.a+h.c+1-h.b);
   if(h.type==2)note(s,h.a+h.c+1-h.j);
  }
 }
 void closed(const State&s,const Move&h,int depth){
  if(!on)return;
  for(int k=prevDepth;k>=depth;k--)for(int j=0;j<3;j++){
   int x=tails[k][j];
   if(x>=0&&s.at(s.pos[x]+1)==heads[k][j])note(s,1+s.pos[x]);
  }
  spent(s,h);
 }
 int pop(const State&s,const WindowPenalty&w,double pressure){
  int g=0,used=0;double worst=-1.e20;
  while(size&&used<limit){
   int u=jobs[--size];where[u]=0;
   int i=1+s.pos[u];if(i==N||s.p[i]!=next[u])continue;
   int v=next[u];popped[u]=v;used++;
   auto q=junction[u][v];
   double val=res[u]+bid[v]-(q&524287)*.001*s.invQG+(q>>19)*.000002;
   if(w.total)val+=(w.D[i]+w.D[i-1])*pressure;
   if(mode&32)val-=trust[u]*.007*scal;
   if(val>worst)worst=val,g=i;
  }
  return g;
 }
} queue0;

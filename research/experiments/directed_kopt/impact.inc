// Keep the recent failed and successful attempts as a sparse incidence
// graph. A local search can start at an unresolved exchange and follow
// edges to the other links that have competed with it.
struct Impact{
 int mode=0;
 struct Hit{short peer,head;};
 Hit adj[505][8];
 int count[505]={},latest[256]={},n=0;
 long visits=0,used=0,waves=0,depth=0;
 void push(int a,int b,int c){
  if(a<0||b<0||c<0)return;
  int &z=count[a];
  if(z&&adj[a][(z-1)&7].peer==b)return;
  adj[a][z++&7]={(short)b,(short)c};
 }
 void track(const State&s,const Move&m){
  int a=s.at(m.a-1),b=s.p[m.b-1],c=s.p[m.c];
  if(a<0||m.c+1==N)return;
  latest[n++&255]=a;
  push(a,b,s.p[m.b]);push(b,c,s.p[m.c+1]);push(c,a,s.p[m.a]);
  if(mode&2){
   push(a,c,s.p[m.c+1]);push(b,a,s.p[m.a]);push(c,b,s.p[m.b]);
  }
  ++visits;
 }
 Hit sample(int u,RNG&r){
  if(!count[u])return {-1,-1};
  ++used;return adj[u][(count[u]-1-r.range(min(count[u],8)))&7];
 }
} impact;

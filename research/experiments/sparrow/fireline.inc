// A relocation that nearly worked can get much cheaper when the same gap
// acquires a different neighbor. Keep both possible attachment points and
// wake a waiting block when either end of the destination changes.
struct Fireline{
 int mode=0;
 struct Offer{short a,b,opposite;};
 struct Task{short a,b,slot,side;};
 Offer wait[2][505][2];
 unsigned nr[2][505]{};
 Task q[128];
 int put=0,pop=0;
 DIAGNOSTIC
 void reset(){memset(nr,0,sizeof nr);put=pop=0;}
 void save(const State&s,const Move&m,double margin,double unit){
  if(!(mode&1)||m.type||margin<-(mode&16?.8:mode&32?.19:.42)*unit)return;
  int a=m.a,b=m.b,c=m.c+1;
  bool first=b-a<c-b;
  int i=first?a:b,j=(first?b:c)-1,g=first?c:a;
  if(j-i>=(mode&128?5:16))return;
  int from=s.at(g-1),to=s.at(g);
  for(int k=0;k<2;k++){
   int v=k?to:from;if(v<0)continue;
   int r=nr[k][v]++&1;
   wait[k][v][r]={short(s.p[i]),short(s.p[j]),short(k?from:to)};
   REG
  }
 }
 void touch(int x,int y){
  if(!(mode&1))return;
  for(int k=0;k<2;k++){
   int v=k?y:x,other=k?x:y;
   if(v<0)continue;
   int n=nr[k][v];
   for(int t=0;t<min(n,(mode&8)?2:1);t++){
    auto &w=wait[k][v][(n-t-1)&1];
    if(other==w.opposite||w.a==y||w.b==x)continue;
    q[(put++)&127]={w.a,w.b,short(v),short(k)};
    TRIGGER
   }
   if(!(mode&64))nr[k][v]=0;
  }
  pop=max(pop,put-128);
 }
 void changed(const State&s,const Move&m){
  if(!(mode&1))return;
  for(int i:{m.a,m.a+m.c+1-m.b,m.c+1})touch(s.at(i-1),s.at(i));
 }
 bool pull(const State&s,Move&m){
  if(put==pop)return false;
  Task h=q[(pop++)&127];
  int a=s.pos[h.a],c=s.pos[h.b]+1,k=s.pos[h.slot]+1-h.side;
  if(a>=c||c-a>16||(a<=k&&k<=c))return false;
  m.a=min(a,k);m.b=k<a?a:c;m.c=max(k,c)-1;
  deltaBlock(s,m);
  CHECK
  return true;
 }
} fireline;

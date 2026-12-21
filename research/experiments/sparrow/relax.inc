struct Relax {
 int mode=0,bad=0,cap=0;
 double fee=0;
 // When A and B exchange places only the edges between them change sign.
 int change(const State&s,const Move&m)const{
  if(!bad&&!cap)return precedenceBlock(s,m)?0:10000;
  int r=0,a=m.a,b=m.b,c=m.c;
  bool left=(b-a<=c-b+1);
  int l=left?a:b,h=left?b:c+1,x=left?b:a,y=left?c+1:b;
  for(int k=l;k<h;k++){
   int u=s.p[k];
   for(int v:(left?succ[u]:pred[u]))r+=unsigned(s.pos[v]-x)<unsigned(y-x);
   if(r>cap)return 10000;
   if(bad)for(int v:(left?pred[u]:succ[u]))r-=unsigned(s.pos[v]-x)<unsigned(y-x);
  }
  return r+bad>max(cap,bad)?10000:r;
 }
 void adjust(double t,double scale,double temp){
  cap=t>(mode&8?.93:.81)?0:mode&4?5:2;
  fee=scale*(mode&1?.145:.30)*(.6+1.8*t*t);
  if(mode&32)fee=(mode&1?3.4:5.5)*temp+scale*(.02+.19*t*t*t);
  if(!cap)fee=2*scale;
 }
 bool target(State&s,Move&m,RNG&r)const{
  int q=r.range(bad);
  for(int k=0;k<N;k++){
   int u=s.p[k];
   for(int v:succ[u]){
    int h=s.pos[v];
    if(h>k||q--!=0)continue;
    bool side=r.range(2);
    int z=min(k-h,1+r.range(4));
    if(r.range(3)==0)z=1;
    if(side){
     m.a=max(0,h-r.range(4));m.b=k-z+1;m.c=k;
    }else{
     m.a=h;m.b=h+z;m.c=min(N-1,k+r.range(4));
    }
    deltaBlock(s,m);return true;
   }
  }
  return false;
 }
 int violation(State&s)const{
  int t=0;
  for(int u=0;u<N;u++)for(int v:succ[u])t+=s.pos[u]>s.pos[v];
  return t;
 }
} relaxD;

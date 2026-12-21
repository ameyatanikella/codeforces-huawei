// Given a directed block, rank each admissible insertion gap using two new
// links, the lost link and the affine cost line of the block's two totals.
static double shock[65536],therm,baseNoise;
static int lenG,keepG,toss;
static bool heatBath(const State&s,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 int a=(BADN&&r.range(4)==0)?(s.pos[BADA[r.range(BADN)]]+1)%N:r.range(N);
 int len=min(N-a,r.range(16)<keepG?coalFwd[s.p[a]]:1+r.range(lenG));
 int b=a+len,x=s.p[a],y=s.p[b-1],lo0=0,hi0=N-len;
 for(int i=a;i<b;i++){
  int u=s.p[i];
  lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);
  for(int v:pred[u])if(s.pos[v]<a)lo0=max(lo0,s.pos[v]+1);
  for(int v:succ[u])if(s.pos[v]>=b)hi0=min(hi0,s.pos[v]-len);
 }
 if(lo0>hi0)return false;
 int l=s.at(a-1),h=s.at(b);
 auto value=[&](int i,int j){uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;};
 double alpha=price*INV_B*(s.PP[b]-s.PP[a]),beta0=price*INV_B*(s.PO[b]-s.PO[a]);
 double c0=value(l,x)+value(y,h)-value(l,h)-alpha*s.PO[a]+beta0*s.PP[a];
 unsigned mask=r.next()&65535;double T=therm/invT,ss=0;
 int pos=-1;double best=c0+T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
 for(int k=lo0;k<=hi0+len;k++){
  if((k>=a&&k<=b)||(k<a?k:k-len)<lo0||(k<a?k:k-len)>hi0)continue;
  int i=s.at(k-1),j=s.at(k);
  double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k];
  double nx=shock[(mask+k)&65535]*T;
  if(z+nx>best)best=z+nx,pos=k,ss=nx;
 }
 if(pos<0)return false;
 m.a=min(a,pos);m.c=max(b,pos)-1;m.b=pos<a?a:b;deltaBlock(s,m);
 carry=toss?coins[r.next()&4095]/invT:max(0.,ss);return true;
}

// A pair of cuts gets a score without choosing the lengths yet. Search
// forward and backward for an interleaving pair that restores connectivity.
static int crossed[505][6],xc[505],nx,scan;
static double term,edgeScale;
static int16_t merit[505][505];
static inline int crossVal(const State&s,int a,int c){
 int u=s.p[a-1],v=s.p[c-1],x=s.p[a],y=s.p[c];
 return merit[u][y]+merit[v][x]-merit[u][x]-merit[v][y];
}
static void pairCuts(const State&s,int u){
 int a=s.pos[u]+1,n=0,k[6];
 if(a<N)for(int z=0;z<PREFN[u];z++){
  int b=s.pos[PREF[24*u+z]&65535];
  int d=abs(b-a);
  if(!b||d<2)continue;
  int v=s.p[b-1],x=s.p[a],y=s.p[b];
  int A=WindowPenalty::distance(x,b)+WindowPenalty::distance(y,a);
  int B=WindowPenalty::distance(u,b-1)+WindowPenalty::distance(v,a-1);
  int g=crossVal(s,a,b)-int(term*28000*(double(d)/N+.16*min(9,min(A,B))));
  if(n>=6&&g<=k[5])continue;
  int t=min(n,5);
  while(t&&k[t-1]<g)k[t]=k[t-1],crossed[u][t]=crossed[u][t-1],--t;
  k[t]=g;crossed[u][t]=y;n=min(6,n+1);
 }
 xc[u]=n;
}
static inline bool braid(const State&s,RNG&r,Move&m,int width,int bias){
 int u=r.range(N),x=s.pos[u]+1;
 if(!xc[u]||x>=N)return false;
 int y=s.pos[crossed[u][r.range(1+r.range(xc[u]))]];
 if(x>y)swap(x,y);
 if(!x||x+1>=y)return false;
 int a=0,b=0,c=0,d=0;
 double best=-1e99;
 for(int j=0;j<scan;j++){
  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  int A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k;
  if(!A||A<0||B>=C||D>=N)continue;
  int f=w&16?crossVal(s,A,C):crossVal(s,B,D);
  ll cost=(s.PO[D]-s.PO[B])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B])*(s.PO[C]-s.PO[A]);
  double q=f-cost*edgeScale;
  if(q>best)best=q,a=A,b=B,c=C,d=D,m.dC=cost;
 }
 if(!a)return false;
 m.type=2;m.a=a;m.b=b;m.c=d-1;m.j=c;
 auto add=[&](int i,int j){
  int x=s.p[i-1],y=s.p[j-1],v=s.p[i],w=s.p[j];
  uint32_t l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);
  m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
  m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
 };
 add(a,c);add(b,d);return true;
}

// A target i -> j has two exposed ends. Each third cut trades a
// token-displacement determinant against the price of the new links.
// Sample the third cut conditionally, before the usual acceptance test.
static int rays=atoi(envs("TRI","4")),reps=atoi(envs("DEP","5")),part=atoi(envs("PART","3"));
static double termC=atof(envs("COST","1.42")),repairValue=atof(envs("OPT",".48")),drawR=atof(envs("BETA","1.64")),floorR=atof(envs("FLOOR",".08"));
static inline bool radial(const State&s,RNG&r,Move&m,double invT,double price){
 uint64_t w=r.next();
 int u=int((uint64_t(uint32_t(w))*N)>>32);
 if(int(w>>56&15)<activeP&&na)u=active[((w>>16&65535)*na)>>16];
 else if(!(w&3)&&BADN)u=BADA[((w>>16&65535)*BADN)>>16];
 int i=s.pos[u]+1,entry=tableQ[u][w>>35&31],v=entry&65535;
 if(int((w>>47)&7)<oldP&&recent.count>=4){v=recent.next[u][(w>>56)*recent.count>>8];if(v<0)return false;entry=v;}
 int j=s.pos[v];
 if(j==i||i-1==j)return false;
 int x=i<N?s.p[i]:N,y=j?s.p[j-1]:N;
 bool side=entry>>16&&((w>>40)&3)?bool(entry>>17):bool(w>>42&1);
 bool fw=i<j;
 int lo=fw?(side?j+1:0):j+1,hi=fw?(side?N:i-1):i-1;
 if(hi<lo)return false;
 if(side?WindowPenalty::distance(v,i-!fw)>8:WindowPenalty::distance(u,j-fw)>8)return false;
 uint32_t A=junction[u][v],Z=junction[u][x]+junction[y][v];
 double tick=s.invQG*.001;
 double entropy=hypot(drawR/invT,floorR*scal);
 ll O0=s.PO[i],P0=s.PP[i],o=s.PO[j]-O0,p=s.PP[j]-P0;
 double q=termC*price*INV_B,best=-1e100;
 int bestk=-1;
 int n=min(reps,hi-lo+1);
 int seed=int(w>>51)%min(8,hi-lo+1);
 for(int t=0;t<n;t++){
  int step=t<3?t:t==3?seed:1+int(r.range(part*GAP));
  if(!t&&(w>>44&3)==0)step=(side?coalFwd[v]:coalBwd[u])-1;
  int k=side?lo+step:hi-step;
  if(t>=4&&t%3==2){
   if(side&&y!=N&&PREFN[y]){
    int z=PREF[24*y+r.range(min(PREFN[y],7))]&65535;
    int l=s.pos[z];if(l>=lo&&l<=hi)k=l;
   }else if(!side&&x!=N&&nr[x]){
    int z=invQ[x][r.range(min(5,nr[x]))];int l=s.pos[z]+1;if(l>=lo&&l<=hi)k=l;
   }
  }
  if(k<lo||k>hi||k==bestk)continue;
  int a=k?s.p[k-1]:N,b=k<N?s.p[k]:N;
  uint32_t B=junction[y][b],C=junction[a][x],X=junction[a][b],g=A+B+C,h=Z+X;
  int dg=int(g&524287)-int(h&524287),dr=int(g>>19)-int(h>>19);
  ll bill=(s.PO[k]-O0)*p-(s.PP[k]-P0)*o;
  double z=dg*tick-dr*2e-6-q*bill;
  if(repairValue){
   double m1=(y==N||b==N)?0.:res[y]+bid[b]-(B&524287)*tick+(B>>19)*2e-6;
   double m2=(a==N||x==N)?0.:res[a]+bid[x]-(C&524287)*tick+(C>>19)*2e-6;
   z+=repairValue*min(scal*1.4,max(m1,m2));
  }
  z+=entropy*shock[r.next()&65535];
  if(z>best){best=z;bestk=k;m.dGi=dg;m.dEi=dr;m.dC=bill;}
 }
 if(bestk<0)return false;
 m.a=min({i,j,bestk});m.c=max({i,j,bestk})-1;m.b=i+j+bestk-1-m.a-m.c;
 return true;
}

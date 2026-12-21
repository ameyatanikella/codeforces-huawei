// Preselect locations of a third cut. Staleness can affect efficiency only.
// The actual proposal and any continuation always use the live state.
static int chartK=atoi(envs("KT","4")), spanK=atoi(envs("SK","4")), shareK=atoi(envs("QK","15"));
static double refundK=atof(envs("RK",".74")), wallK=atof(envs("WK",".088"));
static void chartGap(const State&s,int u){
 int i=s.pos[u]+1;
 double f=.001*s.invQG,unit=.001+min(.01,s.invQG)*38;
 int*x=tableQ[u];
 for(int h=0,p0=0;h<chartK&&p0<32;h++){
  int v=x[p0]&65535,from=p0,j=s.pos[v];
  do{p0++;}while(p0<32&&(x[p0]&65535)==v);
  if(j==i||j+1==i)continue;
  int l=i==N?N:s.p[i],r=j?s.p[j-1]:N;
  double best=-1e30,other=-1e30;
  int top=0,alt=0;
  ll dp=s.PP[j]-s.PP[i],do0=s.PO[j]-s.PO[i];
  for(int side=0;side<2;side++){
   int b=side?j:i;
   int e=i<j?(side?N-j:i):i-j-1;
   int edge=0;
   for(int k=1;k<=min(e,spanK);k++){
    int c=side?b+k:b-k;
    int a=c?s.p[c-1]:N,d=c==N?N:s.p[c];
    int y=side?a:d;
    int q=side?(i<j?i+k-1:i-1):(i<j?j-k:j);
    int w=WindowPenalty::distance(y,q);
    if(i>j){
     edge=w;
     for(int h=1;h<k;h++)edge+=WindowPenalty::distance(s.p[side?c-1-h:c+h],side?q-h:q+h);
    }else{if(w>8)break;edge+=w;}
    uint32_t e1=junction[r][d],e2=junction[a][l],e0=junction[a][d];
    double u1=(e1&524287)*f-(e1>>19)*2e-6,u2=(e2&524287)*f-(e2>>19)*2e-6;
    double val=u1+u2-((e0&524287)*f-(e0>>19)*2e-6);
    double g1=r==N||d==N?0.:res[r]+bid[d]-u1,g2=a==N||l==N?0.:res[a]+bid[l]-u2;
    ll dc=(s.PO[c]-s.PO[i])*dp-(s.PP[c]-s.PP[i])*do0;
    val+=refundK*max(g1,g2)-dc*INV_B-unit*wallK*min(12,edge);
    int code=(side+1)*65536+v+(k<<18);
    if(val>best){other=best;alt=top;best=val;top=code;}
    else if(val>other){other=val;alt=code;}
   }
  }
  if(top)for(int k=from;k<p0;k++)x[k]=(k-from)%3==2&&alt?alt:top;
 }
}

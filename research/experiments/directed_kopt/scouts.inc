// Several short descents share only statistics and the best legal order.
// Count transitions in the original orientation. A reverse pass consumes
// the transposed frequencies. Nothing about an input survives this solve.
struct Scouts{
 int mode=0,number=0,offset=0;
 bool probe=false;
 int count[505][505]={},hist[505][10]={};
 long tried=0;
 double pilot=0,time=0,before=0;
 void save(const State&s){
  if(mode&65536){
   if(!validOrder(s.p)||fullCost(s.p)>B||s.cost!=fullCost(s.p)||abs(s.F()-scoreF(s.p))>1.e-8||mirrored)abort();
  }
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1);
   hist[u][number]=v;
   if(v>=0)++count[u][v];
  }
  pilot+=100.*exp(s.F())/U;++number;
 }
 void bias(double f,double unit){
  if(probe||!number||!relief.strength||(mode&8192))return;
  double a=unit*(mode&16?.036:mode&32?.144:mode&64?.235:.081)*clamp(((mode&128?.63:.946)-f)*5.,0.,1.);
  for(int x=0;x<N;x++)for(int y=0;y<N;y++){
   double p=double(mirrored?count[y][x]:count[x][y])/number;
   if(mode&256)p=sqrt(p);
   if(mode&512)p=p*(1-p);
   relief.rebate[x][y]+=float(a*p);
  }
 }
 void enter(){
  if(probe||!number||!(mode&1024))return;
  int n=recent.count=number;
  for(int x=0;x<N;x++)copy_n(hist[x],n,recent.next[x]);
  recent.slot=n;recent.indexRows();chronicle.index();
 }
} scouts;

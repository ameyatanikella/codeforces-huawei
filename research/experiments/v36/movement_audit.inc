#include <cassert>
#include <fstream>
#include <sstream>
struct Contrast{
 struct D{double gap,even,one,all;};
 D end[505][33];
 int money[65][505];
 double single;
 D solve(const State&s,const WindowPenalty&w,int m,double price,double pressure){
  int pp[505], *p=pp+1;
  p[-1]=p[N]=N;copy_n(s.p.begin(),N,p);
  auto val=[&](int a,int b){
   return a==N||b==N?0.:sv(a,b)*s.invQG-.002*rv(a,b);
  };
  for(int d=1-m;d<m;++d){
   int *c=money[d+32];c[0]=0;
   for(int i=0;i<N;i++){
    int x=WindowPenalty::distance(p[i],i+d);
    c[i+1]=c[i]+(x>8?1000000:x*w.multiplier[p[i]])-w.D[i];
   }
  }
  for(int i=0;i<=N;i++)for(int r=0;r<m;r++)end[i][r]={-1e20,-1e20,-1e20,-1e20};
  single=0;
  end[0][0]={0,0,0,0};
  for(int a=0;a<=N;a++){
   for(int j=a;j<min(N+1,a+m);j++){
    double f=val(p[a-1],p[j])-val(p[a-1],p[a]);
    auto c=end[a][0];c.gap+=f;c.even+=f;c.one+=f;c.all+=f;
    for(int r=1;r<min(a+1,m);r++){
     double u=val(p[a-1-r],p[j])-val(p[a-1],p[a]);auto t=end[a][r];
     if(j==a)c.gap=max(c.gap,u+t.gap),c.one=max(c.one,u+t.even);
     c.even=max(c.even,u+(j==a?t.even:t.one));c.all=max(c.all,u+t.all);
    }
    if(a==N)return c;
    if(j==a){end[a+1][0]=c;continue;}
    int left=j-a;
    for(int b=j+1;b<=min(N,a+m);b++){
     int x=p[b-1];int right=b-j;
     bool ok=true;
     for(int y:pred[x])if(s.pos[y]>=a&&s.pos[y]<j){ok=false;break;}
     if(!ok)break;
     int* A=money[32+right];int* B=money[32-left];
     int bill=A[j]-A[a]+B[b]-B[j];
     if(bill>500000)continue;
     double cost=(s.PP[j]-s.PP[a])*(s.PO[b]-s.PO[j])-(s.PO[j]-s.PO[a])*(s.PP[b]-s.PP[j]);
     double d=val(x,p[a])-val(p[j-1],p[j])-pressure*bill-price*INV_B*cost;
     single=max(single,f+d+val(p[j-1],p[b])-val(p[b-1],p[b]));
     auto&t=end[b][right];
     t.gap=max(t.gap,d+c.gap);t.even=max(t.even,d+c.even);
     t.one=max(t.one,d+c.one);t.all=max(t.all,d+c.all);
    }
   }
  }
  abort();
 }
} contrast;
static Intervals iv;
static int future[2][505];
static int matches(const vector<int>&order,int k){
 int out=0;
 for(int i=1;i<N;i++)out+=future[k][order[i-1]]==order[i];
 return out;
}
static int measureMotion(char** files){
 for(int j=0;j<N;j++)for(int k=0;k<N;k++)junction[j][k]=(sr(j,k)&131071)+((sr(j,k)>>17)<<19);
 for(int id=0;id<2;id++){
  ifstream f(files[id+2]);int a=-1;
  for(int i=0;i<N;i++){
   int x;f>>x;assert(f&&x>=1&&x<=N);--x;
   if(a>=0)future[id][a]=x;
   a=x;
  }
  future[id][a]=-1;
 }
 ifstream f(files[0]),b(files[1],ios::binary);
 string line;int frames=0;
 double levels[]={.21,.44,.63,.83};
 WindowPenalty w;fill_n(w.multiplier,N,4);
 State s;vector<int> route(N);
 int16_t readin[505];int prev=0;
 while(frames<4&&getline(f,line)){
  if(line.rfind("EPOCH ",0))continue;
  int iter,want;double time,heat,F,best,cost,loss,P;string label;
  istringstream data(line);data>>label>>iter>>time>>heat>>F>>best>>cost>>loss>>P>>want;
  b.read((char*)readin,N*2);assert(data&&b&&prev+16384==iter);prev=iter;
  if((iter&65535)&&time<levels[frames])continue;
  copy_n(readin,N,route.begin());s.init(route);w.init(s);
  if(!(iter&65535))w.adjust(s);
  else{
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
  }
  assert(w.total==want&&s.cost<=B);
  if(time<levels[frames])continue;
  double scale=s.F()/F;
  assert(scale>.00099&&abs(cost-(s.cost*INV_B)/scale)<.0005);
  double price=1+.71*initialExtraPrice(s)*max(0.,1-time/.747),pressure=scale*P;
  for(int m:{8,16,28}){
   auto v=contrast.solve(s,w,m,price,pressure);
   double full=iv.solve(s,w,0,N,m,price,pressure,0.,0);
   assert(abs(v.all-full)<1.e-10&&v.gap>=contrast.single-1.e-10&&v.even>=v.gap-1.e-10&&v.all>=v.even-1.e-10);
   auto t=s;auto u=w;bool ok=iv.apply(t,u,0,N,0.,price,pressure);
   double real=t.F()-s.F()-(price-1)*(t.cost-s.cost)*INV_B-pressure*(u.total-w.total);
   assert(!ok||(real>0.&&real<=full+1.e-10));
   int changes=0;
   for(int i=0;i<N-1;i++)changes+=t.pos[s.p[i]]+1!=t.pos[s.p[i+1]];
   printf("%.2f,%d,%d,%d,%.10g,%.10g,%.10g,%.10g,%d,%d,%d,%.10g,%.10g,%.10g,%.10g,%.10g,%d,%d,%d,%d\n",
    levels[frames],N,m,w.total,contrast.single/scale,v.gap/scale,v.even/scale,v.all/scale,iv.runs,iv.connected,ok,real/scale,
    (logq(t.G)-logq(s.G))/scale,(s.cost-t.cost)*INV_B/scale,.002*(s.E-t.E)/scale,pressure*(w.total-u.total)/scale,
    u.total,changes,matches(t.p,0)-matches(s.p,0),matches(t.p,1)-matches(s.p,1));
  }
  ++frames;
 }
 return frames!=4;
}

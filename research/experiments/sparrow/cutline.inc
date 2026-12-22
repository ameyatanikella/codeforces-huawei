// Diagnostic only. Save the final uninterrupted sequence of accepted
// routes. Solve counterfactual selection problems after the solver ends.
// No decision from this analysis can influence the timed search.
struct Cutline{
 static constexpr int M=24576;
 struct Frame{
  short dest[505];
  double value;
  ll c;
  int penalty;
 };
 Frame p[M];int count=0;bool dir=false;
 long taken=-1;
 void logstep(const State&s,int debt,long ac){
  if(mirrored!=dir){count=0;taken=-1;dir=mirrored;}
  if(ac==taken)return;
  taken=ac;
  Frame&x=p[count++%M];x.value=s.F();x.c=s.cost;x.penalty=debt;
  int a=N;
  for(int v:s.p)x.dest[a]=v,a=v;
  x.dest[a]=N;
 }
 Frame&at(int i){return p[i%M];}
 void solve(){
  if(!count||dir!=mirrored||BEST.p.empty())return;
  double now=elapsed();
  int last=count-1,beg=max(0,count-M),peak=last;
  const double unit=.001+38*min(.01,BEST.invQG);
  auto points=[](double f){return 100.*exp(f)/U;};
  double raw=-1e12;
  for(int i=beg;i<=last;i++){
   Frame &x=at(i);
   if(!x.penalty&&x.c<=B&&x.value>=raw){peak=i;raw=x.value;}
  }
  fprintf(stderr,"cutline %d %d %.10f %.10f\n",count,last-peak,points(BEST_F),points(raw));
  RNG r{713897991};
  int start[505],temp[505];
  vector<int>route(N);
  for(int len:{32,128,512,2048,8192}){
   int size=min(len,last-beg);if(size<3)break;
   int paths=0,legal=0,improved=0;
   double high=-1e20,approx=-1e20;
   int trials=len>=8192?7:len>=2048?13:25;
   for(int k=0;k<trials;k++){
    int end=k==0?last:k==1?peak:k==2?min(last,peak+size/2):k%3?peak+r.range(size)-size/2:last-r.range(max(1,min(last-beg,3*size)));
    end=clamp(end,beg+size,last);
    int from=end-size,source=size,sink=size+1;
    Dinic cut(size+2);fill_n(start,N+1,-1);
    for(int i=0;i<size;i++){
     auto &x=at(from+i),&y=at(from+i+1);
     double d=y.value-x.value-.15*unit*(y.penalty-x.penalty);
     if(k>3&&(k&1))d+=unit*.012*(1.-coins[r.next()&4095]);
     if(d>0)cut.add(source,i,d);else cut.add(i,sink,-d);
     int prev=-1;
     for(int u=0;u<=N;u++)if(x.dest[u]!=y.dest[u]){
      int j=start[u];start[u]=i;
      if(j>=0&&j!=prev)cut.add(i,j,1e12);
      prev=j;
     }
    }
    cut.flow(source,sink);
    copy_n(at(from).dest,N+1,temp);
    double f=at(from).value;
    for(int i=0;i<size;i++)if(cut.lvl[i]>=0){
     auto &x=at(from+i),&y=at(from+i+1);f+=y.value-x.value;
     for(int u=0;u<=N;u++)if(x.dest[u]!=y.dest[u]){
      if(temp[u]!=x.dest[u])abort();temp[u]=y.dest[u];
     }
    }
    approx=max(approx,f);
    int j=0,y=temp[N];
    while(j<N&&y!=N)route[j++]=y,y=temp[y];
    if(j!=N||y!=N)continue;
    paths++;
    if(!validOrder(route)||fullCost(route)>B)continue;
    legal++;
    double v=scoreF(route);high=max(high,v);improved+=v>BEST_F+1e-11;
   }
   fprintf(stderr,"line %d %d %d %d %d %.10f %.10f\n",size,trials,paths,legal,improved,points(approx),points(high));
   if(size<len||elapsed()>now+2.2)break;
  }
  fprintf(stderr,"offline %.5f\n",elapsed()-now);
 }
} cutline;

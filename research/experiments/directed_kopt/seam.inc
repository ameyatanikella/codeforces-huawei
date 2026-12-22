// A request i -> j splits the path. Its closing cut k creates j -> k
// and k -> i. For each of the two pieces, store where its end could be
// detached while leaving the better replacement link, and one alternative.
// All proposals still use the current exact gain, price and time constraints.
struct Seams{
 int left[505][2],right[505][2],plan=0;
 bool have=false,dir=false;
 double spent=0;
 long long samples=0,lens=0,steps=0;
 Near near;
 void refresh(const State&s){
  if(!plan)return;
  auto start=elapsed();
  if(plan&64)if(!have||dir!=mirrored){
   near.build(s,9,.59,.17);have=true;dir=mirrored;
  }
  int route[506];route[0]=route[N+1]=N;copy(s.p.begin(),s.p.end(),route+1);
  double unit=.001+38*s.invQG,inv=1./unit,ss=s.invQG*.001;
  int reach=plan&4?11:5;
  auto loss=[&](int a,int b){
   if(a==N||b==N)return 0.;
   unsigned e=junction[a][b];
   double f=(res[a]+bid[b]-(e&524287)*ss+(e>>19)*.000002)*inv;
   if(plan&64)f=.53*f+.47*min(2.,double(near.gap[a][b]));
   return f;
  };
  double open[505];
  for(int k=0;k<=N;k++){
   int u=route[k];open[k]=loss(u,route[k+1]);
   if(u!=N&&(plan&16))open[k]-=.015*trust[u];
  }
  for(int t=0;t<N;t++){
   int v=s.p[t];
   for(int d:{0,1}){
    auto out=d?right[v]:left[v];out[0]=2;out[1]=3;
    double first=-1e6,second=-1e6;
    int bound=min(reach,d?N-t:t+1);
    for(int h=2;h<=bound;h++){
     int a=d?t:t+1-h,b=a+h;
     int target=d?b:a;
     double val=open[target]-(plan&2?0.:plan&8?.22:.75)*loss(route[a],route[b+1]);
     val-=(plan&32?.025:.089)*(h-2);
     if(val>first){second=first;out[1]=out[0];out[0]=h;first=val;}
     else if(val>second){second=val;out[1]=h;}
    }
   }
  }
  spent+=elapsed()-start;
 }
 void gaps(const State&s,int i,int j,int&x,int&y,int len){
  if(len<2||!plan)return;
  ++steps;
  if(plan&1){
   x=max(2,coalBwd[s.p[i-1]]);y=max(2,coalFwd[s.p[j]]);
  }else{
   x=left[s.p[i-1]][len!=2];y=right[s.p[j]][len!=2];
  }
  if(plan&128){x=min(8,x);y=min(8,y);}
  if(plan&256){x=i!=j&&len==2?max(x,coalBwd[s.p[i-1]]):x;y=i!=j&&len==2?max(y,coalFwd[s.p[j]]):y;}
  if(plan&512){x=max(1,coalBwd[s.p[i-1]]);y=max(1,coalFwd[s.p[j]]);}
  samples+=x>2;samples+=y>2;lens+=x+y;
 }
} seams;

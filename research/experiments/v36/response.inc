struct Responses{
 struct Value{
  float time=0,age=0,warm=0,first=0,cold=0,score=0,tokens=0,risk=0,hard=0,incr=0,place=0,wall=0,pr0=0,speed=0;
  unsigned last=0,shifts=0;
 };
 Value a[505][505];
 int seen=0,t=0;
 double clock=0;
 void add(const vector<Record>&x,int first,int last){
  double s=0,base=0,c=0,e=0,tp=0;
  for(int h=first;h<last;h++){
   auto&r=x[h];s+=r.f-r.press*r.total;base+=r.f;c+=r.c;e+=r.e;tp+=r.temp;
  }
  double w=1./(last-first);s*=w;base*=w;c*=w;e*=w;tp*=w;
  double inv=1./max(.013,tp);
  for(int h=first;h<last;h++){
   auto&r=x[h];++seen;
   clock+=1./max(.013,r.temp);
   double g=r.f-r.total*r.press;
   double d=0;
   if(h>first){auto&p=x[h-1];d=(g-p.f+p.total*p.press)*inv;}
   for(int i=0;i<N;i++){
    int u=r.id[i],v=r.next[u];
    if(i+1<N){
     auto&z=a[u][v];
     z.time+=r.fraction;z.age+=r.temp;
     z.speed+=1./max(.013,r.temp);
     if(!z.last)z.first=r.fraction;
     z.last=seen;
     z.score+=(g-s)*inv;
     z.hard+=(r.f-base)*inv;
     z.tokens-=(r.c-c)*inv;
     z.risk-=(r.e-e)*inv;
     z.wall+=min(6,WindowPenalty::distance(u,i)+WindowPenalty::distance(v,i+1));
     z.place+=i;z.pr0+=double(i)*i;
    }
    if(h>first){
     int y=x[h-1].next[u];
     if(v!=y){
      if(v!=N)a[u][v].incr+=d,a[u][v].shifts++;
      if(y!=N)a[u][y].incr-=d,a[u][y].shifts++;
     }
    }
   }
  }
 }
 void attach(array<float,43>&f,int u,int v,double part)const{
  auto&z=a[u][v];int n=book0.live[u][v];
  if(!n)return;
  double m=n+6.,h=z.place/n;
  double c[]={z.time/(n*part),z.first/part,z.speed/n/(clock/seen),z.age/n,
     log1p(z.warm),log1p(z.cold),log(2.+z.cold)-log(2.+z.warm),z.wall/m,
     sqrt(max(0.,z.pr0/n-h*h))/N,z.score/m,z.hard/m,z.tokens/m,z.risk/m,
     z.incr/(z.shifts+12.),z.score/sqrt(m)};
  copy_n(c,15,f.begin()+28);
 }
} boot;

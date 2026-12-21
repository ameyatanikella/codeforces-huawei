// One provisional link is a choice between paying its full residual and
// paying the price of an opening. The price tracks the target number of
// openings under the current constraints. A stored order gets no rebate.
struct Veil{
 int mode=0;
 double next=0,step=0,open=0,ratio=0,tracked=0;
 int epoch=0,weights=0,scans=0,seeds=0,wins=0,records=0;
 double strength=0,hurdle=0,slope,unit,limit,base=0;
 float rebate[505][505];
 int weak[505],count=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  step=mode&1?.06:mode&2?.012:.032;
  ratio=mode&4?.008:mode&8?.075:.029;
  strength=0;
 }
 void update(const State&s,double frac,double T){
  slope=.001*s.invQG;unit=.001+38*min(.01,s.invQG);
  double loss[505];
  double a[505],b[505];
  for(int u=0;u<N;u++)a[u]=res[u],b[u]=bid[u];
  auto reward=[&](int u,int v){
   unsigned q=junction[u][v];
   return (q&524287)*slope-(q>>19)*.000002;
  };
  // Local opportunity at each endpoint. Easily repaired openings receive
  // greater credit than poor arcs which are unavoidable in this corridor.
  if(mode&16){
   int left[505],right[505];
   for(int u=0;u<N;u++){
    left[u]=lo[u];right[u]=hi[u];
    for(int v:pred[u])left[u]=max(left[u],s.pos[v]+1);
    for(int v:succ[u])right[u]=min(right[u],s.pos[v]-1);
   }
   for(int pass=0;pass<2;pass++){
    double value[505];fill_n(value,N,-1e9);
    for(int u=0;u<N;u++)for(int v:preferred[u]){
     int i=s.pos[u],j=s.pos[v];
     auto debt=[&](int x,int k){
      int pos=k-(s.pos[x]<k);
      double charge=((s.PO[k]-s.PO[s.pos[x]])*PIN[x]-(s.PP[k]-s.PP[s.pos[x]])*O[x])*INV_B;
      int d=max(0,max(left[x]-pos,pos-right[x]));
      return clamp(charge,-.2*unit,unit)+.042*min(10,d)*unit;
     };
     double w=reward(u,v)-.56*min(debt(u,j),debt(v,i+1))-.1*unit*abs(i+1-j)/N;
     int x=pass?v:u;
     value[x]=max(value[x],w-(pass?a[u]:b[v]));
    }
    for(int u=0;u<N;u++){
     double &r=pass?b[u]:a[u];
     r+=.62*clamp(value[u]-r,-.43*unit,.3*unit);
    }
   }
  }
  auto risk=[&](int u,int v){
   return a[u]+b[v]-reward(u,v)+(mode&32?.24*min(unit,tax[u][v]):0.);
  };
  for(int k=0;k<N-1;k++)loss[k]=risk(s.p[k],s.p[k+1]);
  int x=N-1-max(1,int(N*ratio));
  nth_element(loss,loss+x,loss+N-1);
  double h=loss[x]+(mode&64?.09:mode&128?-.07:.013)*unit;
  if(!epoch)base=h;
  else if(!(mode&256))base+=.38*(h-base);
  else base=base+.33*(tracked-ratio)*unit/sqrt(ratio);
  if(mode&512)base=h;
  if(mode&1024)base=(.115+2*T/unit)*unit;
  epoch++;
  hurdle=max(.018*unit,base);
  strength=mode&2048?.52:mode&4096?1.06:.87;
  strength*=clamp(((mode&8192)?.79:.957)-frac,0.,.16)*6.25;
  limit=(mode&16384?.34:1.1)*unit;
  double smooth=(mode&32768?.19:mode&65536?.033:.0)*unit;
  if(mode&131072)smooth=.87*T;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   double r=risk(u,v)-hurdle;
   double z=smooth?.5*(sqrt(r*r+smooth*smooth)+r):max(0.,r);
   rebate[u][v]=float(strength*min(z,limit));
  }
 }
 void scan(const State&s){
  if(!strength){count=0;return;}
  count=0;
  for(int k=0;k+1<N;k++){
   int u=s.p[k],v=s.p[k+1];
   if(rebate[u][v]>.025*unit)weak[count++]=u;
  }
  ++scans;open+=count;
  tracked+=.13*(double(count)/N-tracked);
 }
 bool close(State&s,WindowPenalty&w,RNG&r,double price,double invT,double pressure){
  if(!count||!strength)return false;
  int u=weak[r.range(count)],v=s.at(s.pos[u]+1);
  if(v<0||rebate[u][v]<=.015*unit)return false;
  ++seeds;
  Move m;m.type=3;m.a=m.b=m.c=s.pos[u]+1;
  prevDepth=layers;
  double grant=(mode&262144?0.:.58)*coins[r.next()&4095]/invT;
  if(!chainStep(s,w,m,grant,price,pressure,layers))return false;
  tide.record(s);++wins;
  if(!w.total){records+=s.F()>BEST_F;offerBest(s);}
  return true;
 }
 void show(){fprintf(stderr,"veil %d %.4f %d %d %d\n",epoch,open/max(1,scans),seeds,wins,records);}
 inline double local(int x,int y,int z,int A,int B,int C)const{
  return rebate[x][B]+rebate[y][C]+rebate[z][A]-rebate[x][A]-rebate[y][B]-rebate[z][C];
 }
 inline double add(const State&s,const Move&m)const{
  if(!strength||m.type)return 0.;
  int a=m.a,b=m.b,c=m.c;
  return local(a?s.p[a-1]:N,s.p[b-1],s.p[c],s.p[a],s.p[b],c+1<N?s.p[c+1]:N);
 }
} relief;

 // A group of times from the single archived walk.
 int shape0=atoi(envs("ROUND","1")),points=atoi(envs("DRAW","2")),use0=atoi(envs("TRACE","3")),focus[6],active=0;
 int samples=atoi(envs("OPTIONS","5"));
 double tether=atof(envs("COUPLE",".72")),bias0=atof(envs("CENTER",".72")),solveAge=atof(envs("RECENT",".0"));
 double chance0=atof(envs("MIX",".93")),favor=atof(envs("FAVOR","0"));
 Mask bridges[M];
 int missing(int j,int t)const{
  if(j<=0||j>=N)return 0;
  auto&b=fault.hold[j];return !((t<64?b.a:b.b)>>(t&63)&1);
 }
 void chooseEpochs(int a,int b,RNG&rng){
  if(rng.uni()>=chance0)return;
  active=points;
  for(int x=0;x<points;x++){
   double best=-1.e6;int chosen=0;
   for(int t=0;t<samples;t++){
    int u=rng.range(128);
    double test=rng.uni()+bias0*(missing(a,u)+missing(b,u))+solveAge*(u/128.);
    if(test>best)best=test,chosen=u;
   }
   focus[x]=chosen;
  }
 }
 double amend(int j,double ordinary,int first,int second){
  if(!active)return ordinary;
  int open=0;
  for(int h=0;h<active;h++)open+=missing(j,focus[h]);
  double p=open/double(active),m=1.-fault.hold[j].total/128;
  if(shape0==1)return ordinary-tether*p;
  if(shape0==2)return ordinary-tether*(p-m);
  if(shape0==3)return ordinary-tether*(open!=0);
  if(shape0==4)return open?abs(j-first)-10000:ordinary;
  if(shape0==5)return open?min(abs(j-first),abs(j-second))-10000:ordinary;
  return ordinary;
 }
 void suggest(const State&s,int l,int r,bool rev){
  fill_n(bridges,units+1,Mask{});
  if(!active||!use0)return;
  if(!(policy&2)&&use0&2)fill_n(seats,r-l,Mask{});
  for(int h=0;h<active;h++){
   int t=focus[h],v=units,base=0;
   int inv[505];
   for(int k=l;k<r;k++)inv[fault.loc[t][s.p[k]]]=s.p[k];
   int list[505];int nn=0;
   for(int i=0;i<units;i++)list[nn++]=fault.loc[t][job[i].from];
   sort(list,list+nn);
   for(int x=0;x<nn;x++){
    int b=own[inv[list[rev?nn-1-x:x]]];
    if(use0&1)job[v].pref.mark(b);
    if(use0&2)seats[base].mark(b);
    bridges[v].mark(b);
    base+=job[b].len;v=b;
   }
  }
 }

// A batch is one run of consecutive updates. Undo any self-contained
// portion of that batch whose cumulative loss exceeds its new draw.
// Components are separated by an unchanged agent. Accordingly they
// share neither a modified arc nor a newly inverted pair.
struct Unwind{
 State snap[6];
 ll inspected=0,accepted=0,saved=0,changed=0,blocked=0;
 double temp=atof(envs("FALL",".38")),begin=atof(envs("WHEN",".32")),end=atof(envs("DONE",".938")),factor=atof(envs("FREQ","1.68")),beta=atof(envs("STRESS","1"));
 int depth=atoi(envs("LAYERS","1")),period=atoi(envs("PERIOD","4096")),switcher=atoi(envs("CONTROL","0")),mtype=atoi(envs("COUNT","0")),baseK=0;
 double cool=atof(envs("COOLED",".045"));
 bool use(double f)const{return f>=begin&&f<end;}
 int run(State&s,WindowPenalty&w,RNG&r,double T,double price,double pressure,long step,double frac){
  if(!use(frac)||step%period)return -1;
  int total=0;
  bool any=false;
  if(switcher&&r.range(16)<switcher)return -1;
  for(int k=0;k<depth;k++){
   if((step/period)&((1<<(k*2))-1))break;
   State&b=snap[k];
   if(b.p.empty()){b=s;continue;}
   ll dc=0,dg=0,de=0;
   int l=0,rr=-1,cl=0,h=0;int low[260],high[260];
   bool had=false;
   for(int i=0;i<N;i++){
    if(b.p[i]==s.p[i])continue;
    int a=i,z=i;
    while(i<N&&(i<=z||b.p[i]!=s.p[i])){
     z=max(z,b.pos[s.p[i]]);i++;
    }
    ++inspected;
    ll co=0;int ag=0,ae=0,pen=0;
    for(int j=a;j<=i;j++){
     int x=b.at(j),y=s.at(j);
     uint32_t o=sr(b.at(j-1),x),u=sr(s.at(j-1),y);
     ag+=int(o&131071)-int(u&131071);ae+=int(o>>17)-int(u>>17);
     if(j==i)break;
     co+=(b.PO[j]-s.PO[s.pos[x]])*PIN[x];
     if(!w.freeAll)pen+=w.multiplier[x]*WindowPenalty::distance(x,j)-w.D[j];
    }
    double f=dlogqFast(s.G,s.invQG,ag*.001)-price*co*INV_B-ae*.000002-pen*pressure*beta;
    if(f>temp*T*coins[r.next()&4095]){
     dc+=co;dg+=ag;de+=ae;
     low[h]=a;high[h++]=i;
     if(!had)l=a;
     had=true;rr=i;cl+=i-a;
    }else ++accepted;
   }
   if(had&&s.cost+dc<=B){
    for(int i=0;i<h;i++)copy(b.p.begin()+low[i],b.p.begin()+high[i],s.p.begin()+low[i]);
    s.rebuild(l,rr-1);s.cost+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();total+=h;saved+=h;changed+=cl;
    if(!w.freeAll){
     for(int j=l;j<rr;j++)w.refresh(s,j);
     w.prefix[0]=0;for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
     w.total=w.prefix[N];
    }
    if(!w.total)offerBest(s);
    any=true;
   }else if(had)blocked++;
  }
  for(int k=0;k<depth&&((step/period)&((1<<(k*2))-1))==0;k++)snap[k]=s;
  return any?total:0;
 }
};

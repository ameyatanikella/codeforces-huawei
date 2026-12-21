 double reduce=atof(envs("EDGES",".25")),retain=atof(envs("ADJ",".17"));
 double weightHist=atof(envs("WEIGHTH",".68")),weightSlot=atof(envs("WEIGHTS","2.02"));
 double depth0=atof(envs("STEP",".12")),discount=atof(envs("ROLL","0")),debt=atof(envs("BILL","0"));
 double neutral=atof(envs("SAME",".05")),feeClock=atof(envs("CLOCKP","0"));
 int preview=atoi(envs("PRE","0")),broad=atoi(envs("BROAD","0")),attend=atoi(envs("SIZE","5"));
 Mask seats[505];int where[505];
 void expand(const State&s,int l,int r,bool rev){
  for(int i=0;i<units;i++)for(int k=pi[i];k<pi[i+1];k++)where[k]=i;
  if(broad&1)for(int t=0;t<pi[units];t++){
   double top[12];int arg[12],n=0;
   for(int i=0;i<units;i++){
    if(job[i].early>t||job[i].late<t)continue;
    double score=net.bySlot[rev?r-1-t:l+t][job[i].from];if(score<=0)continue;
    if(n==attend&&score<=top[n-1])continue;
    int j=min(attend-1,n);
    while(j&&score>top[j-1])top[j]=top[j-1],arg[j]=arg[j-1],--j;
    top[j]=score;arg[j]=i;n=min(n+1,attend);
   }
   seats[t]={};for(int i=0;i<n;i++)seats[t].mark(arg[i]);
  }
 }
 // Cost already charged on entry includes every inversion of a chosen
 // piece relative to the jobs still waiting. Price the next append by
 // testing the same residual runs. This is only a pruning estimate.
 double look(Mask a,int last,int tm,int expire,int m,double inv){
  Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
  int base=a.first();Mask q={};
  if(preview&1)q.mark(base);
  if(preview&2)if(last+1<m&&a.has(last+1))q.mark(last+1);
  if(preview&4)q=q|heads;
  if(preview&8)q=q|(job[last].pref&a);
  if(preview&16)q=a;
  double price=-1.24;
  while(q){
   int i=q.pop();auto&z=job[i];
   if(z.early>tm||z.late<tm||(i!=expire&&job[expire].late<tm+z.len)||(z.pred&a))continue;
   ll bill=0;
   Mask b=a&prefix(i);
   while(b){
    int u=b.first(),e;
    if(u<64){
     U64 v=(~b.a)&(~0ULL<<u);
     if(v){e=__builtin_ctzll(v);b.a&=(~0ULL<<e);}
     else {e=64;b.a=0;}
    }else{
     e=64+__builtin_ctzll((~b.b)&(~0ULL<<(u-64)));b.b&=(~0ULL<<(e-64));
    }
    bill+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;
   }
   price=max(price,value[last][i]-bill*inv);
  }
  return price;
 }

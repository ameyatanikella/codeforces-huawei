struct Contest {
 struct Entry{
  State route;
  double fit=0;
  int next[505];
  void set(const State&s){
   route=s;
   for(int i=0;i<N;i++)next[s.p[i]]=s.at(i+1);
  }
  void evaluate(const WindowPenalty&w,double price,double fee){
   int loss=0;
   for(int i=0;i<N;i++){
    int u=route.p[i];loss+=w.multiplier[u]*w.distance(u,i);
   }
   fit=route.F()-(price-1.)*route.cost*INV_B-fee*loss;
  }
  int gap(const Entry&other){
   int k=0;
   for(int i=0;i<N;i++)k+=next[i]!=other.next[i];
   return k;
  }
 } a[16];
 int pool[16],count=0,round=0,num=0,base=0,wins=0,choices=0,turnover=0;
 int branches=clamp(atoi(envs("BRANCH","3")),2,8),lives=clamp(atoi(envs("PARENTS","1")),1,6);
 int steps=atoi(envs("STEPS","16384"));
 double alt=atof(envs("ALT",".06")),start=atof(envs("START",".16")),end=atof(envs("END",".965"));
 void play(State&s,WindowPenalty&w,double price,double fee,double frac){
  if(frac<start||frac>=end)return;
  if(!count){a[0].set(s);pool[0]=0;count=base=1;return;}
  a[count].set(s);pool[count]=count;count++;
  round++;
  if(round==branches){
   for(int i=0;i<count;i++)a[pool[i]].evaluate(w,price,fee);
   if(alt<0)for(int i=0;i<base;i++)a[pool[i]].fit+=alt*(.001+38*s.invQG);
   sort(pool,pool+count,[&](int u,int v){return a[u].fit>a[v].fit;});
   turnover+=pool[0]>=base;
   int have=1;
   for(int j=1;j<count&&have<lives;j++){
    bool take=true;
    for(int u=0;u<have;u++)if(a[pool[u]].gap(a[pool[j]])<N*alt){take=false;break;}
    if(take)swap(pool[have++],pool[j]);
   }
   for(int i=0;i<have;i++){
    int j=pool[i];
    if(i==j)continue;
    swap(a[i],a[j]);
    for(int z=i+1;z<have;z++)if(pool[z]==i)pool[z]=j;
    pool[i]=i;
   }
   count=base=have;
   round=0;num++;
  }
  int idx=round<base?round:0;
  if(a[idx].route.p!=s.p){
   s=a[idx].route;
   w.init(s);for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];choices++;
  }
 }
};

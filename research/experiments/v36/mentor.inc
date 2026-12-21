 struct Reference{
  int occurrences=0,n=0,l=N,r=0,g=0,span=0;
  int prior=0,count=0,possible=0,fit=0,rank=0,broken=0,blocked=0,capped=0,trial=0,won=0;
  int distance=505,out=505;double gain=0,cost=0,weak=0;
  vector<int>p,need;vector<int>build;
  int ids[M],m=0;
 };
 vector<Reference> ref;
 void load(const State&s){
  FILE *f=fopen(getenv("TUTOR"),"r");if(!f)abort();
  int seen,n;
  while(fscanf(f,"%d %d",&seen,&n)==2){
   Reference e;e.occurrences=seen;e.n=n;
   vector<int> q(n);for(int&x:q)if(fscanf(f,"%d",&x)!=1)abort();
   e.l=*min_element(q.begin(),q.end());e.r=e.l+n;e.p.resize(N);
   iota(e.p.begin(),e.p.end(),0);copy(q.begin(),q.end(),e.p.begin()+e.l);
   auto p=s.p;vector<int>pos(N);
   int runs=1;vector<char>left(N+1,1);
   for(int i=0;i<N;i++){
    int x=e.p[i];pos[x]=i;p[i]=s.p[x];e.span=max(e.span,abs(x-i));
    runs+=int(x&&left[x-1])+int(x+1<N&&left[x+1])-1;
    e.g=max(e.g,runs);left[x]=0;
   }
   for(int i=1;i<N;i++)if(pos[i]!=pos[i-1]+1){e.need.push_back(i);e.weak+=memory0.strength(s.p[i-1],s.p[i]);}
   if(!validOrder(p)||fullCost(p)>B)abort();
   e.gain=100*(exp(scoreF(p))-exp(s.F()))/U;
   e.cost=(s.cost-fullCost(p))*INV_B*100*exp(s.F())/U;
   if(e.gain>1.e-9)ref.push_back(e);
  }
  fclose(f);
 }
 bool sequence(const State&s,Reference&e,int l,int r,bool rev){
  e.m=0;int old=-1;
  for(int k=0;k<r-l;k++){
   int o=own[s.p[e.p[rev?r-1-k:l+k]]];
   if(o!=old){old=o;e.ids[e.m++]=o;}
  }
  if(e.m!=units){fprintf(stderr,"shape %d %d\n",e.m,units);abort();}
  Mask a=prefix(units);int v=units,m=units,tm=0,maximum=0,worst=0;
  for(int k=0;k<m;k++){
   int i=e.ids[k];const Job&z=job[i];
   Mask h={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
   Mask choices=(h|job[v].pref)&a;int b=h.first();
   if(b+1<m&&a.has(b+1))choices.mark(b+1);
   if(tm<z.early||tm>z.late||(z.pred&a)||!a.has(i))abort();
   if(!choices.has(i)&&tm<z.late){e.blocked++;return false;}
   a.del(i);tm+=z.len;v=i;
   Mask h1={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
   if(h1.count()>cap){e.capped++;return false;}
  }
  return true;
 }
 void mentor(const State&s,RNG&rng){
  load(s);int steps=atoi(envs("DRAWS","420"));
  double until=elapsed()+45.;
  for(int t=0;t<steps;t++){
   auto [l,r]=select(s,rng);int rev=rng.range(2);
   vector<int> ready;
   for(int j=0;j<int(ref.size());++j){
    auto &e=ref[j];e.prior++;
    if(l>e.l||r<e.r)continue;
    e.count++;int missing=0;
    for(int x:e.need)if(x!=l&&x!=r&&!brk[x-1])missing++;
    e.distance=min(e.distance,missing);if(missing)continue;
    e.possible++;ready.push_back(j);
   }
   if(ready.empty())continue;
   prepare(s,rng,l,r,rev);
   for(int j:ready)if(sequence(s,ref[j],l,r,rev))ref[j].fit++;
  }
  for(auto&e:ref)printf("%d %d %d %d %d %d %d %.12f %.12f %.6f %d %d %d %d %d %d %d %d %d\n",N,e.occurrences,e.l,e.r,e.span,e.g,int(e.need.size()),e.gain,e.cost,e.weak,e.prior,e.count,e.possible,e.fit,e.distance,e.blocked,e.capped,e.trial,e.won);
 }

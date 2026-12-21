 auto data=get(argv[1],N);if(data.size()<25)return 0;
 int sh=4*M<N?6:13;
 auto snap=[&](){
  vector<int>a;
  for(int k=0;k<N;k++){
   a.push_back(PREFN[k]);a.push_back(nr[k]);
   for(int v:preferred[k])a.push_back(v);
   for(int j=0;j<PREFN[k];j++)a.push_back(PREF[k*24+j]);
   for(int i=0;i<nr[k];i++)a.push_back(invQ[k][i]);
   for(auto v:tableQ[k])a.push_back(v);
  }
  return a;
 };
 vector<vector<int>> logs;int entries=0;
 for(int which=0;which<2;which++){
  makeCandidates();prepareIncoming();initQ(sh);int index=0;
  for(auto &r:data){
   State s;s.init(vector<int>(r.id,r.id+N));if(r.fraction>.95)continue;
   if(!which){
    int k=draw0.updates;draw0.observe(s,r.fraction,sh);
    if(k!=draw0.updates)logs.push_back(snap());
   }else{
    bool change=r.fraction>=observed.wake;
    observed.sample(s,r.fraction,sh);
    if(change){
     auto test=snap();auto&gold=logs.at(index++);
     if(test!=gold){
      int diff=0;for(int i=0;i<int(min(test.size(),gold.size()));i++)diff+=test[i]!=gold[i];
      fprintf(stderr,"Mismatch at %s %d, %d of %d\n",argv[1],index,diff,int(gold.size()));abort();
     }
     entries+=gold.size();
    }
   }
  }
  if(which&&index!=int(logs.size()))abort();
 }
 printf("%d %d\n",int(logs.size()),entries);return 0;
}

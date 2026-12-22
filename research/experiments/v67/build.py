from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static State BEST;', '''static bool biased=false;
static vector<uint32_t> raw;
static State BEST;''')
s=s.replace('static void offerBest(const State&s){\n if(s.cost>B)return;', '''static void offerBest(const State&s){
 if(s.cost>B||biased)return;''')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 double guideAt=atof(envs("START",".16")),window=atof(envs("EPOCH",".027"));
 const double stopGuide=atof(envs("STOP",".6")),step=atof(envs("STEP","55")),decay=atof(envs("DECAY",".65"));
 vector<pair<int,int>> change;
 auto restore=[&](){
  if(!biased)return;
  for(auto [e,num]:change){
   uint32_t t=SR[e]=raw[e];
   junction[e/N][e%N]=(t&131071)+((t>>17)<<19);
  }
  biased=false;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
 };
 if(soft)raw=SR;
 ''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>=guideAt){
    restore();
    if(!win.total)offerBest(s);
    if(frac<stopGuide){
     guideAt=min(stopGuide,frac+window);
     // Penalize persistent links or, with negative STEP, reinforce them.
     // Recover the original matrix before every update and every DP solve.
     static int charge[505*505];
     int count=0;
     for(auto [e,num]:change){
      int x=charge[e]=int(num*decay);
      if(x)change[count++]={e,x};
     }
     change.resize(count);
     for(int i=1;i<N;i++){
      int e=N*s.p[i-1]+s.p[i];
      if(!charge[e])change.push_back({e,0});
      charge[e]+=int(step);
     }
     for(auto& [e,num]:change){
      num=charge[e];uint32_t t=raw[e];
      int dr=clamp(int(t>>17)+num,0,1000)-int(t>>17);
      int gain=clamp(int(t&131071)-int((num-dr)*.002/s.invQG),0,100000);
      SR[e]=gain+((int(t>>17)+dr)<<17);
      junction[e/N][e%N]=gain+((int(t>>17)+dr)<<19);
     }
     biased=true;fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
    }else guideAt=2.;
   }
   if(soft&&dual.mode''')
s=s.replace(' if(mainPass&&shortlist&&frac>=nextMerge', ' if(!biased&&mainPass&&shortlist&&frac>=nextMerge')
s=s.replace('\n closeWindows();\n offerBest(s);','\n restore();closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_v67.cpp').write_text(s)

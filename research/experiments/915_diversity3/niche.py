from build import *
def niche(s,mode):
 s=s.replace(' void save(const State&s){\n  for(int i=0;i<N;++i)next', ''' double quality[16]{};
 void save(const State&s,double qualityNow){
  if(count==16){
   int close=0,same=-1,worst=0;
   int hit[16]{};
   for(int k=0;k<N-1;++k){
    auto row=next[s.p[k]];
    for(int j=0;j<16;j++)hit[j]+=row[j]==s.p[k+1];
   }
   for(int i=0;i<16;i++){
    if(hit[i]>same)same=hit[i],close=i;
    if(quality[i]<quality[worst])worst=i;
   }
   POLICY
  }
  quality[slot]=qualityNow;
  for(int i=0;i<N;++i)next'''.replace('POLICY',mode))
 s=s.replace('recent.save(peak);','recent.save(peak,high);').replace('double f=s.F();\n     if(f>high)', 'double f=s.F()-pressure*win.total;\n     if(f>high)')
 return s
def anchors(s,mode):
 return s.replace('    double f=s.F();\n     if(f>high)', '''    double f=s.F()-pressure*win.total;
     if(recent.count>=4){
      int cnt[16]{},closest=0;
      for(int k=0;k<N-1;++k){
       auto row=recent.next[s.p[k]];
       for(int j=0;j<recent.count;j++)cnt[j]+=row[j]==s.p[k+1];
      }
      for(int j=0;j<recent.count;j++)closest=max(closest,cnt[j]);
      f-=BETA*scal*closest;
     }
     if(f>high)'''.replace('BETA',str(mode)))
v={'crowd':niche(base,'slot=same*10>=N*9?close:worst;if(qualityNow<quality[slot])return;'),
'shelves':niche(base,'if(slot>=6){slot=same*10>=N*9&&close>=6?close:worst;if(qualityNow<quality[slot])return;}'),
'compete':niche(base,'if(same*100>95*N){slot=close;if(qualityNow<quality[slot])return;}'),
'far':anchors(base,.085),'farther':anchors(base,.22)}
compile_cases(v,sys.argv[1:])

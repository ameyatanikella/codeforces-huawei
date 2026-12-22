from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
s=s[:s.index('static void exactBitmaskDP')]+s[s.index('static bool smallSearch'):]
s=s.replace('if(N<=15||elapsed()>=deadline)return;', 'if(elapsed()>=deadline)return;').replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
if name=='pelagic':
 s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 // Run several short branches at a common temperature. Give the
 // best branch the worst one's next slice. Keep their other siblings.
 State pop[4];
 int branches=0,current=0,rounds=0;
 double nextRound=.19;
 auto charge=[&](const State&x){
  double f=x.F()-double(x.cost)*INV_B*(price-1);
  if(!win.freeAll)for(int k=0;k<N;k++)
   f-=pressure*win.multiplier[x.p[k]]*win.distance(x.p[k],k);
  return f;
 };
 auto loadBranch=[&](){
  s=pop[current];win.init(s);
  for(int i=0;i<N;i++){
   win.prefix[i+1]=win.prefix[i]+win.D[i];hist[s.p[i]]=s.at(i+1);
  }
  win.total=win.prefix[N];high=-1e20;
  refreshBad(s);updateCoalitions(s,rng);
 };''')
 s=s.replace('   if(soft&&frac>=reflect', '''   if(soft&&frac>=nextRound&&!(iters&8191)){
    if(!branches){
     branches=N>200?3:2;fill_n(pop,branches,s);
    }else{
     pop[current]=s;
     if(++current==branches||frac>=.76){
      int best=0,worst=0;
      double values[4];
      for(int j=0;j<branches;j++){
       values[j]=charge(pop[j]);
       if(values[j]>values[best])best=j;
       if(values[j]<values[worst])worst=j;
      }
      if(frac>=.76){current=best;nextRound=2.;}
      else{
       if(++rounds%3==0&&values[best]>values[worst]+2/invT)pop[worst]=pop[best];
       current=0;
      }
     }
     loadBranch();
     if(frac>=.76)branches=0;
    }
    nextRound= max(nextRound,frac)+.010;
   }
   if(soft&&frac>=reflect''')
 s=s.replace('    mirror(s,win,shortlist);','''    mirror(s,win,shortlist);
    for(int j=0;j<branches;j++){
     reverse(pop[j].p.begin(),pop[j].p.end());pop[j].rebuild(0,N-1);
    }''')
elif name=='undertow':
 s=s.replace('static void offerBest(const State&s){','''static bool altered;
static void offerBest(const State&s){
 if(altered)return;''')
 s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 // Short guided excursions. Charge a small set of persistent edges,
 // restore their exact integer values before comparing legal routes.
 double wave=.34,wake=0;
 int pairA[505],pairB[505],paid[505],np=0;
 auto clearWave=[&](){
  if(!altered)return;
  for(int i=0;i<np;i++){
   int a=pairA[i],b=pairB[i];
   SR[a*N+b]-=unsigned(paid[i])<<17;
   junction[a][b]-=unsigned(paid[i])<<19;
  }
  altered=false;np=0;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  if(!win.total)offerBest(s);
 };''')
 s=s.replace('   if(soft&&frac>=reflect', '''   if(altered&&(frac>=wake||frac>=reflect||frac>=nextMerge||frac>=.965))clearWave();
   if(soft&&!altered&&frac>=wave&&frac<.925&&frac+.01<reflect&&frac+.009<nextMerge){
    wave=frac+.036;wake=frac+.007;
    int amount=clamp(int(1.8e6/invT),60,520);
    for(int k=1;k<N;k++){
     int a=s.p[k-1],b=s.p[k];
     if(trust[a]<8||pivotRng.range(10))continue;
     double loss=res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b);
     if(loss<-.55*scal)continue;
     pairA[np]=a;pairB[np]=b;paid[np++]=amount;
     SR[a*N+b]+=unsigned(amount)<<17;
     junction[a][b]+=unsigned(amount)<<19;
    }
    altered=true;fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
   }
   if(soft&&frac>=reflect''')
 s=s.replace(' closeWindows();\n offerBest(s);',' clearWave();closeWindows();\n offerBest(s);')
else:raise ValueError(name)
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)

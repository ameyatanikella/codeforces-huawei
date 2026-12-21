"""Compile-time policy experiments. Keep any link forecasts outside of the repair chain."""
def forecast37():
    add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/dissolve'))
    rep('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){
     updateCoalitions(s,rng);
     if(soft&&frac>=beginBreak&&frac<endBreak&&recent.count>=2){
      riskScores(s,frac,win);
      if(chooseBreaks&1){
       static pair<double,int> key[505];
       for(int i=0;i<N-1;i++){
        int u=s.p[i],v=s.p[i+1];
        double val=sv(u,v)*s.invQG-.002*rv(u,v);
        double gap=(max(0.,BESTV[u]-val)+gammaX*bid[v])/(.001+38*min(s.invQG,.01));
        key[i]={-(gapPrice*dropRisk[i]+(1.-gapPrice)*4*gap),u};
       }
       nth_element(key,key+BADN-1,key+N-1);
       for(int i=0;i<BADN;i++)BADA[i]=key[i].second;
      }
      if(chooseBreaks&2){
       double scores[505],temp[505];int a=0;
       int cap=int(fixedShare*(N-1));
       for(int i=0;i<N-1;i++){
        double g=dropRisk[i];
        if(chooseBreaks&4)g+=shock[splitNoise.next()&65535]*1.7;
        scores[i]=temp[i]=g;
       }
       nth_element(temp,temp+cap,temp+N-1,greater<double>());
       for(int i=0;i<N;i++)if(i+1==N||scores[i]>=temp[cap]||i-a+1>=16||splitNoise.range(16)==0){
        for(int j=a;j<=i;j++)coalFwd[s.p[j]]=i-j+1,coalBwd[s.p[j]]=j-a+1;
        a=i+1;
       }
      }
      if(chooseBreaks&8){
       na=0;
       for(int i=0;i<N-1;i++)if(dropRisk[i]>-2.)active[na++]=s.p[i];
      }
     }
    }''')

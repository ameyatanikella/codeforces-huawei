inject('static ll fullCost(const vector<int>&p){','''static bool mirrored;
static ll anchorCost;''')
change('ll ctx=L0,c=0;','ll ctx=0,c=anchorCost;')
change('c+=PIN[a]*ctx+POUT[a]*O[a];','c+=PIN[a]*ctx;')
change('Qsum+=Qv[i];','Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];')
change('buf+=to_string(out[k]+1);','buf+=to_string(out[mirrored?N-1-k:k]+1);')
inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','''
// Reversing the route interchanges the two factors of every ordered
// token product. The fixed bill is paid once in either orientation.
static void mirror(State&s,WindowPenalty&w,unsigned shortlist){
 mirrored=!mirrored;
 swap(O,PIN);swap(pred,succ);swap(ANC_BS,DESC_BS);
 reverse(topo.begin(),topo.end());
 for(int i=0;i<N;i++){
  int l=lo[i];lo[i]=N-1-hi[i];hi[i]=N-1-l;
  data0[i]={int(O[i]),int(PIN[i]),int16_t(lo[i]),int16_t(hi[i])};
  swap(res[i],bid[i]);xc[i]=0;
  for(int j=0;j<i;j++){
   swap(SR[i*N+j],SR[j*N+i]);
   swap(merit[i][j],merit[j][i]);swap(tax[i][j],tax[j][i]);
   swap(weight[i][j],weight[j][i]);swap(dead[i][j],dead[j][i]);
  }
 }
 for(int t=0;t<recent.count;t++){
  int a[505];fill_n(a,N,-1);
  for(int u=0;u<N;u++){int v=recent.next[u][t];if(v>=0)a[v]=u;}
  for(int u=0;u<N;u++)recent.next[u][t]=a[u];
 }
 auto flip=[&](State&x){reverse(x.p.begin(),x.p.end());x.rebuild(0,N-1);};
 flip(s);flip(BEST);w.init(s);
 for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
 for(int i=0;i<net.n;i++)reverse(net.p[i],net.p[i]+N);
 makeCandidates();initQ(shortlist);prepareIncoming();
}''')
change('double nextMerge=.625;','''double nextMerge=.625;
 double reflect=atof(envs("FLIP",".45")),period=atof(envs("INTERVAL",".25"));
 double repr=atof(envs("REPRICE","0"));''')
inject('   if(soft&&dual.mode','''   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){
    reflect+=period;
    mirror(s,win,shortlist);
    if(repr>0){
     edgePrices((1.-repr)*s.invQG+repr*BEST.invQG);makeCandidates();initQ(shortlist);prepareIncoming();
    }
    high=-1e20;
    for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
   }''')
change('double cutoff=.82;', '''int mobility=0;
   for(int i=0;i<N;++i)mobility+=hi[i]-lo[i];
   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;''')

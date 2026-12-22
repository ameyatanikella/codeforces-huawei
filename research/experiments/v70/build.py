from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static ll fullCost(', 'static ll offsetBill=0;\nstatic ll fullCost(').replace('ll ctx=L0,c=0;', 'll ctx=L0,c=offsetBill;')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 double flipAt=atof(envs("FLIP",".41")),period=atof(envs("SPAN",".32"));
 bool rev=false;
 auto reflect=[&](){
  rev=!rev;
  ll constant=0;
  for(int u=0;u<N;u++){
   constant+=(L0-POUT[u])*(PIN[u]-O[u]);
   swap(lo[u],hi[u]);lo[u]=N-1-lo[u];hi[u]=N-1-hi[u];
   swap(res[u],bid[u]);
   for(int v=0;v<u;v++){
    swap(SR[u*N+v],SR[v*N+u]);
    swap(tax[u][v],tax[v][u]);swap(weight[u][v],weight[v][u]);
    swap(junction[u][v],junction[v][u]);swap(merit[u][v],merit[v][u]);
   }
  }
  offsetBill+=constant;
  swap(ANC_BS,DESC_BS);swap(pred,succ);swap(O,PIN);
  for(int u=0;u<N;u++){
   data0[u]={int(O[u]),int(PIN[u]),int16_t(lo[u]),int16_t(hi[u])};
   xc[u]=0;coalFwd[u]=coalBwd[u]=1;
  }
  auto flip=[](State&q){
   if(q.p.empty())return;
   reverse(q.p.begin(),q.p.end());q.rebuild(0,N-1);
#ifdef CHECK_FLIP
   if(q.cost!=fullCost(q.p)||fabs(q.F()-scoreF(q.p))>1e-10)abort();
#endif
  };
  flip(s);flip(BEST);
  win.init(s);for(int i=0;i<N;i++)win.prefix[i+1]=win.prefix[i]+win.D[i];
  for(int k=0;k<net.n;k++)reverse(net.p[k],net.p[k]+N);
  recent.count=recent.slot=na=BADN=0;
  high=-numeric_limits<double>::infinity();
  makeCandidates();prepareIncoming();
  for(int u=0;u<N;u++)fillQ(u,shortlist);
 };
 ''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&N>=100&&frac>=flipAt&&frac<.97&&win.total>=0&&!BEST.p.empty()){
    reflect();flipAt+=period;
   }
   if(soft&&dual.mode''')
s=s.replace('if(mainPass&&shortlist&&frac>=.08+memory0','if(!rev&&mainPass&&shortlist&&frac>=.08+memory0')
s=s.replace('\n closeWindows();\n offerBest(s);','\n if(rev)reflect();\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_v70.cpp').write_text(s)

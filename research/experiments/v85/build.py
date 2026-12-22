from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace(' double nextMerge=.625;', ''' State other;
 bool hot=false;
 long offered=0,flips=0;
 const double ratioT=atof(envs("HOT","1.32")),warmAt=atof(envs("BEGIN",".28")),finish=atof(envs("FIN",".92"));
 const int burst=atoi(envs("BURST","2048")),cycle=atoi(envs("CYCLE","8192"));
 RNG trade(rng.s^0xb103289);
 auto exchange=[&](){
  swap(s,other);
  win.init(s);
  for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];
  win.total=win.prefix[N];
 };
 double nextMerge=.625;''')
s=s.replace('   if(t>deadline)break;', '''   if(t>deadline){if(hot)exchange();break;}''',1) if False else s
s=s.replace('   tick=1+timeoutR+int(iters>>10);\n   if(t>deadline)break;', '''   tick=1+timeoutR+int(iters>>10);
   if(t>deadline){if(hot)exchange();break;}''')
s=s.replace('   if(soft&&dual.mode', '''   if(hot&&(iters%cycle==0||frac>=finish)){
    int pen=0;
    for(int i=0;i<N;i++){
     int u=other.p[i];pen+=win.multiplier[u]*WindowPenalty::distance(u,i);
    }
    double diff=s.F()-other.F()-(price-1)*(s.cost-other.cost)*INV_B-pressure*(win.total-pen);
    offered++;
    if(diff*(ratioT-1)*invT+coins[trade.next()&4095]>0)flips++;
    else exchange();
    hot=false;
   }
   if(soft&&!hot&&frac>=warmAt&&frac<finish&&iters%cycle==cycle-burst){
    if(other.p.empty())other=s;
    else exchange();
    hot=true;
   }
   if(soft&&dual.mode''')
s=s.replace('if(mainPass&&shortlist)net.save','if(!hot&&mainPass&&shortlist)net.save').replace('if(mainPass&&shortlist&&frac>=nextMerge','if(!hot&&mainPass&&shortlist&&frac>=nextMerge')
s=s.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*(hot?ratioT:1.));')
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE85"))fprintf(stderr,"%ld %ld %ld\\n",iters,offered,flips);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v85.cpp').write_text(s)

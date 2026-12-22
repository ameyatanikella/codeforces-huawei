from build import *
def island(s,mode):
 # Every 1/8th of the budget, detach from a set of frequent links,
 # walk without the penalty, then compare to the old route.
 s=s.replace(' State peak;', ''' State peak,anchor;
 WindowPenalty anchorWin{};
 double excursion=.31;
 int phase=0;''')
 ins='''   if(soft&&frac>=excursion&&frac<.94){
    if(!phase){
     anchor=s;anchorWin=win;
     relief.update(s,frac);
     int first=localChain.range(N);
     for(int k=0;k<COUNT;k++){
      int x=(first+k)%(N-1),a=s.p[x],b=s.p[x+1];
      if(COND)relief.rebate[a][b]-=KICK*scal;
     }
     phase=1;excursion=frac+.013;
    }else if(phase==1){
     relief.update(s,frac);phase=2;excursion=frac+.035;
    }else{
     auto merit=[&](const State&z,int total){return z.F()-(price-1.)*z.cost*INV_B-pressure*total;};
     if(merit(s,win.total)<merit(anchor,anchorWin.total)){s=anchor;win=anchorWin;}
     phase=0;excursion=frac+.064;
    }
    adjustAt=excursion;
   }
'''
 ins=ins.replace('COUNT','max(8,N/9)' if mode==1 else 'N-1').replace('COND','true' if mode==1 else 'localChain.range(7)==0').replace('KICK','.20' if mode==1 else '.16')
 s=s.replace('   if(soft&&frac>=adjustAt){',ins+'   if(soft&&frac>=adjustAt){')
 s=s.replace('mirror(s,win,shortlist);chronicle.index();','''mirror(s,win,shortlist);chronicle.index();
    if(phase){
     reverse(anchor.p.begin(),anchor.p.end());anchor.rebuild(0,N-1);anchorWin.init(anchor);
     for(int k=0;k<N;k++)anchorWin.prefix[k+1]=anchorWin.prefix[k]+anchorWin.D[k];
    }''')
 return s
def elastic(s,mode):
 s=repel(s,.075)
 a=s.index('  if(frac<.86&&recent.count');b=s.index(' inline double local',a)
 return s[:a]+'''  if(frac>.21&&frac<.78&&recent.count>=4){
   double amount=STRENGTH*unit*min(1.,(.78-frac)*6);
   for(int k=0;k<N-1;k++){
    int a=s.p[k],b=s.p[k+1],supply=0;
    for(int t=0;t<recent.count;t++)supply+=recent.next[a][t]==b;
    if(COND)rebate[a][b]-=amount;
   }
  }
 }
'''.replace('COND',('supply==recent.count','supply>recent.count/3&&supply<recent.count','supply==recent.count&&risk(a,b)>-.13*unit')[mode]).replace('STRENGTH',('.055','.042','.11')[mode])+s[b:]
v={'patch':island(base,1),'scatter':island(base,2),'locked':elastic(base,0),'flex':elastic(base,1),'exposed':elastic(base,2)}
compile_cases(v,sys.argv[1:])

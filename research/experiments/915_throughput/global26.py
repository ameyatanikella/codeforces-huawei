from pathlib import Path
s=Path('hyb3b.cpp').read_text()
def edit(a,b):
 global s
 assert s.count(a)==1
 s=s.replace(a,b)
edit('struct Trellis{',Path('global26.inc').read_text()+'\nstruct Trellis{')
edit('  next+=(.985-start)/size;', '''  if((mode26==2||mode26==5)&&!(n%4)&&!BEST.p.empty()){mix26(p[n-1],BEST,mode26);tries26++;}
  next+=(.985-start)/size;''')
edit(' double nextMerge=.625;', ' double nextMerge=.625,next26=.44;')
edit('   if(mainPass&&shortlist&&frac>=nextMerge', '''   if((mode26==1||mode26==3||mode26==4)&&soft&&net.n&&frac>=next26&&frac<.95&&!BEST.p.empty()){
    next26=frac+.034;
    double before26=BEST_F;
    State base=BEST,child,bestChild;
    double top=-1e30;
    for(int trial=0;trial<10&&elapsed()<min(deadline,t+.0025);trial++){
     tries26++;
     auto donor=net.p[net.n-1-rand26.range(min(net.n,560))];
     if(mode26==3)relink26(base,donor);
     else if(splice26(child,base,donor)){
      offerBest(child);
      if(child.F()>top)top=child.F(),bestChild=child;
     }
    }
    bool improved=BEST_F>before26+1e-12;
    gains26+=improved;
    bool jump=mode26==4&&!improved&&frac<.86&&top>BEST_F-2.5*scale&&top>s.F()-pressure*win.total;
    if(jump||improved){
     s=jump?bestChild:BEST;win.total=0;win.init(s);jumps26++;
    }
   }
   if(mainPass&&shortlist&&frac>=nextMerge''')
edit('   anneal(cur,rng,TL*','   mode26=N>=50&&!WARM?atoi(envs("TUNE","0")):0;\n   anneal(cur,rng,TL*')
edit(' fputs(buf.c_str(),stdout);',' fputs(buf.c_str(),stdout);fprintf(stderr," attempts %d gains %d jumps %d",tries26,gains26,jumps26);')
Path('global26.cpp').write_text(s)

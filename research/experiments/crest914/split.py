from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   int plan=atoi(envs("MODE","1"));
   if(N>=50&&cur.cost<=B){
    int laps=plan==1?2:plan==2?3:plan==3?5:2;
    double a=elapsed(),end=TL*.935;
    State original=cur;
    for(int lap=0;lap<laps&&elapsed()<end;lap++){
     if(lap){
      if(plan==4){
       cur=original;
       if(mirrored){reverse(cur.p.begin(),cur.p.end());cur.rebuild(0,N-1);}
      }else cur=BEST;
      net.n=0;net.next=net.start;flow={};drift={};memory0={};
     }
     anneal(cur,rng,a+(end-a)*(lap+1)/laps,.7);
     if(net.n&&elapsed()<end){cur=BEST;net.solve(cur,min(end,elapsed()+TL*.012));}
    }
   }else anneal(cur,rng,TL*(N<50?.962:cutoff),.7);''')
Path('bin/crest914/split.cpp').write_text(s)

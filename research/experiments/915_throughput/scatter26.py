from pathlib import Path
s=Path('hyb3b.cpp').read_text()
def edit(a,b):
 global s
 assert s.count(a)==1
 s=s.replace(a,b)
inc=Path('scatter26.inc').read_text().replace('int i=roll26.range(N);','''int i=roll26.range(N);
   if(scatterMode==3&&p==0)for(int l=0;l<N;l++)if(!id[b.p[l]]&&WindowPenalty::distance(b.p[l],l)){i=l;break;}''').replace('if(scatterMode>=2&&t>1&&p<9)','if(scatterMode>=2&&t>1&&p<9&&p)').replace('if(z>best)a=i','if(scatterMode==3&&WindowPenalty::distance(b.p[i],i))z+=20*scal;\n   if(z>best)a=i')
edit('struct Trellis{',inc+'\nstruct Trellis{')
edit(' double nextMerge=.625;', ' double nextMerge=.625,next26=.43;')
edit('   if(mainPass&&shortlist&&frac>=nextMerge','''   if(soft&&scatterMode&&frac>=next26&&frac<.965&&!BEST.p.empty()){
    next26=frac+.021;
    double f=BEST_F;
    for(int k=0;k<4&&elapsed()<min(deadline,t+.0016);k++){
     State ch;attempt26++;
     if(scatter26(ch,scatterMode==3?s:BEST)){
      offerBest(ch);
      if(scatterMode==3&&ch.F()>s.F()-pressure*win.total){
       s=ch;win.total=0;win.init(s);ent26++;
      }
     }
    }
    if(BEST_F>f+1e-12){
     gain26++;
     if(BEST_F>s.F()-pressure*win.total){s=BEST;win.total=0;win.init(s);ent26++;}
    }
   }
   if(mainPass&&shortlist&&frac>=nextMerge''')
edit('   anneal(cur,rng,TL*','   scatterMode=N>=50&&!WARM?atoi(envs("TUNE","0")):0;\n   anneal(cur,rng,TL*')
edit(' fputs(buf.c_str(),stdout);',' fputs(buf.c_str(),stdout);fprintf(stderr," attempts %d gains %d jumps %d",attempt26,gain26,ent26);')
Path('scatter26.cpp').write_text(s)

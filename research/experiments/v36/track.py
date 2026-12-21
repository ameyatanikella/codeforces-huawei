rep(' double fraction=0;', ' int lines=0;long operations=0,promotion=0,direct=0,softbest=0;int stale[505]={};double fraction=0;')
rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;', '''   if(mainPass&&(t-start)*invDur>lines*.05){
    int same=0,in=0,dis=0,live=0;
    double fs=BEST_F;
    for(int i=0;i<N;i++){
      int u=s.p[i],v=s.at(i+1);
      same+=stale[u]==v;stale[u]=v;
      if(BEST.p.size()){live+=BEST.at(BEST.pos[u]+1)==v;dis+=abs(BEST.pos[u]-i);}
      in+=(i<lo[u]||i>hi[u]);
    }
    fprintf(stderr,"T %d %ld %ld %ld %ld %ld %ld %d %d %d %d %d %.3f %.2f %.3f %.2f %.9f %.9f %.9f %.9f %.9f %.3f\\n",lines,iters,accepted,operations,promotion,direct,softbest,same,live,dis,in,win.total,1e6/invT,pressure*4e6,adj,control,100*exp(fs)/U,100*exp(s.F())/U,s.cost*INV_B,s.G,s.E,price);
    lines++;
   }
   if(t>deadline)break;
   double frac=(t-start)*invDur;''')
rep('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','     operations++;if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){promotion++;')
rep('   int diff=win.delta(s,m,old,reject);','   direct++;int diff=win.delta(s,m,old,reject);')
rep('   win.update(s,m,diff);','   win.update(s,m,diff);softbest+=!win.total;')

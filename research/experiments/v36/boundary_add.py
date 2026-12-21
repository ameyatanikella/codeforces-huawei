def constraints(trace=True):
    add('static double rent;',inc('boundary'))
    # The order of the existing code defines refreshBad before WindowPenalty.
    # Only the precomputed priorities are referenced in the ordering function.
    add('static double BESTV[505];', 'static double attention[505];')
    # Use availability of individual job priorities so a refresh only reads one scalar per end.
    rep('v-max(v,BESTV[a])-gammaX*bid[b],a','v-max(v,BESTV[a])-gammaX*bid[b]-(.001+38*s.invQG)*(max(attention[a],attention[b])+.27*min(attention[a],attention[b])),a')
    rep('   level[j]=a/(a+2.);','   level[j]=a/(a+2.);attention[j]=push*level[j];')
    cut(' double priority(int a,int b)const{','} boundary;')
    add('    refreshBad(s);','    if(soft&&!win.freeAll)boundary.scan(s,win,frac);')
    rep('if(!win.freeAll&&(iters&65535)==0)win.adjust(s);','''if(!win.freeAll&&(iters&65535)==0){
       if(!boundary.price||boundary.from<boundary.begin*.01)win.adjust(s);
       else boundary.weigh(win,s);
      }''')
    # Preserve the additive term at the intervention boundary.
    rep('  ++batches;', '  if(!batches)for(int i=0;i<N;i++)old[i]=w.multiplier[i];\n  ++batches;')
    if trace:
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"WALL %d %d %d %d %d %d\n",boundary.batches,boundary.instances,boundary.total,boundary.hit,boundary.focus,boundary.cost);''')

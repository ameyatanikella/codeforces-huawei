     bool done=tail.a==suffix.a&&tail.b==suffix.b;
     double bonus=weightSlot*net.bySlot[rev?r-1-at:l+at][h0]+weightHist*(rev?net.byArc[h0][f]:net.byArc[f][h0]);
     fit+=bonus-reduce*(t.rank+value[v][i])+depth0*value[v][i]+debt*(C*inv);
     fit+=retain*(i+1<m&&a.has(i+1))-neutral*done;
     if(tail&&(preview||feeClock)){
      int ex=w;
      if(i==w){Mask d=t.due;d.del(z.deadline);ex=dueOrder[d.first()];}
      int next=at+z.len;
      if(preview)fit+=discount*look(tail,i,next,ex,m,inv);
      if(feeClock)fit+=feeClock*min(1.,.18*(job[ex].late-next));
     }
     if(done&&i==k)fit=max(fit,low+.17);

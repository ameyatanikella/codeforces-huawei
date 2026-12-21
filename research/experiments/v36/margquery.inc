    if(open&&net.complete&&k+1<m){
     auto&f=b0[c.src];auto&p=b1[j];
     int u=job[x[c.src].last].last,v=z.from;
     p.tag=f.tag^signs[i];p.amount=f.amount+z.o;p.total=f.total+z.p;
     p.actual=f.actual+inside[i]+(rev?net.arc(v,u):net.arc(u,v))-f.amount*z.p*INV_B;
     auto&entry=net.at(p.tag);
     if(entry.key!=p.tag)continue;
     setsMatched++;
     double q=p.actual-anchor;
     if(rev)q-=(s.PO[N]-p.total)*p.amount*INV_B;
     int at0=rev?entry.first:entry.last;
     for(int index=at0;index>=0;){
      auto&h=net.e[index];closeCount++;
      double now=q+(rev?h.ahead+net.arc(h.job,z.last):h.after-h.pay+net.arc(z.last,h.job));
      if(now>top)top=now,who=j,edge=index,lastK=k;
      index=rev?h.peer:h.link;
     }
    }

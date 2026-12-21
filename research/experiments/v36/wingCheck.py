exec(open('wing.py').read())
add('     if(!tease&&e0!=want)continue;',r'''     int trueEnd=i;
     for(int h=i+1;h<=want;h++){
      Mask q=a;
      bool ok=true;
      for(int u=i;u<h;u++){
       int time=at+u-i;
       if(!a.has(u)||job[u].early>time||job[u].late<time||(job[u].pred&q))ok=false;
       q.del(u);
      }
      while(q)if(job[q.pop()].late<at+h-i)ok=false;
      if(ok)trueEnd=h;
     }
     if(e0!=trueEnd)abort();''')
add('      double d=t.value+value[v][i]-C*inv;',r'''      ll brute=0;
      for(int u=0;u<i;u++)if(a.has(u))for(int x=i;x<e;x++)brute+=job[u].p*job[x].o-job[u].o*job[x].p;
      if(C!=brute)abort();
      Mask left=a;
      for(int x=i;x<e;x++)left.del(x);
      if(g!=left.starts().count())abort();
      bool closed=left==prefix(m).without(prefix(at+e-i));
      int then=at+e-i;
      if(closed!=(i==x0&&(e==then||(e==tail0+1&&(!heads?m:heads.first())==then))))abort();''')
add('   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;',r'''   if(!validOrder(p))abort();
   ll gi,ei;fullGEi(p,gi,ei);
   double shadow=((gi-s.Gi)*.001*s.invQG-(ei-s.Ei)*2.e-6-(fullCost(p)-s.cost)*INV_B)/unit;
   if(abs(shadow-high)>1.e-8)abort();''')

change(' }else Pivot::apply(s,w,ans);','''  State check;check.init(s.p);int tot=0;
  if(check.Gi!=s.Gi||check.Ei!=s.Ei||check.cost!=s.cost||check.PO!=s.PO||check.PP!=s.PP)abort();
  for(int k=0;k<N;k++){
   int x=s.p[k];
   tot+=w.multiplier[x]*w.distance(x,k);
   for(int y:succ[x])if(s.pos[y]<=k)abort();
  }
  if(tot!=w.total)abort();
  ++verified;
 }else Pivot::apply(s,w,ans);''')
inject('static bool arch(', 'static int verified;')
inject(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', r''' fprintf(stderr,"%d\n",verified);''')

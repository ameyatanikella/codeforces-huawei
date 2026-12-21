inject('static bool arch(State&','static long triedA=0,okA=0;static double impactA=0.;')
change(' int u=r.range(N);\n if(BADN&&r.range(3)==0)', ' triedA++;int u=r.range(N);\n if(BADN&&r.range(3)==0)')
change(' Pivot::apply(s,w,ans);',''' okA++;
 double oldValue=s.F();
 Pivot::apply(s,w,ans);
 impactA+=s.F()-oldValue;
 ll g,e;fullGEi(s.p,g,e);if(e!=s.Ei||g!=s.Gi||fullCost(s.p)!=s.cost)abort();
 int tot=0;
 for(int i=0;i<N;i++){
   int u=s.p[i];if(s.pos[u]!=i)abort();
   tot+=w.multiplier[u]*WindowPenalty::distance(u,i);
   for(int v:succ[u])if(s.pos[v]<=i)abort();
 }
 if(w.total!=tot)abort();''')
change(' BADN=0;\n}', ' fprintf(stderr,"%ld %ld %.6f\\n",triedA,okA,impactA);BADN=0;\n}')

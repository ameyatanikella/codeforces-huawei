exec((Path(__file__).parent/'mirror.py').read_text())
change('makeCandidates();initQ(shortlist);prepareIncoming();\n}', '''
 // Reconstruct the opportunity list in the new orientation. Estimate
 // the direct placement bill at either end and the obstruction by
 // nearby predecessors and successors before truncating the lists.
 int lower[505],upper[505];
 for(int u=0;u<N;u++){
  int a=lo[u],b=hi[u];
  for(int v:pred[u])a=max(a,s.pos[v]+1);
  for(int v:succ[u])b=min(b,s.pos[v]-1);
  lower[u]=a;upper[u]=b;
 }
 double local=atof(envs("LOCAL",".47")),dis=atof(envs("DIS",".65")),cost=atof(envs("PRICE",".72"));
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(weight[u][v]>-100.){
  int i=s.pos[u],j=s.pos[v];
  auto penalty=[&](int a,int k,int d){
   int pos=k-(d<k);
   double charge=double((s.PO[k]-s.PO[d])*PIN[a]-(s.PP[k]-s.PP[d])*O[a])*INV_B;
   int gap=max(0,max(lower[a]-pos,pos-upper[a]));
   return cost*clamp(charge,-.4*scal,2.*scal)+dis*scal*min(1.,.24*gap);
  };
  double fee=min(penalty(u,j,i),penalty(v,i+1,j));
  weight[u][v]=sv(u,v)*s.invQG-.002*rv(u,v)-.075*tax[u][v]-local*(fee+scal*.55*abs(i-j)/N);
 }
 makeCandidates();initQ(shortlist);prepareIncoming();
}''')

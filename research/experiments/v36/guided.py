def guidance(debug=True):
    add('static void edgePrices(double t){',inc('entropy')+'\n'+inc('flowcells')+'\n'+inc('belief'))
    rep('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','''if(guide.mode&1)return weight[a][x]-alpha*bid[x]+guide.bonus[a][x]-guide.Q[x]>weight[a][y]-alpha*bid[y]+guide.bonus[a][y]-guide.Q[y];
   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];''')
    rep('double x=weight[u][v]-alpha*res[u];int t=', '''double x=weight[u][v]-alpha*res[u];
   if(guide.mode&2)x+=guide.bonus[u][v]-guide.P[u];
   int t=''')
    add('  int k=count++;\n  while(k&&key[k-1]<value){','''  if(guide.mode&4)value+=guide.value*clamp((guide.bonus[u][v]-guide.Q[v])/matching.temperature,-4.,4.);''')
    add(' makeCandidates();\n vector<pair<string,vector<int>>>seeds;',r''' auto t0=elapsed();guide.init();
 fprintf(stderr,"POSITION %.8g %.8g %.8g %zu\n",elapsed()-t0,cells.residual/N,cells.capacity/N,cells.x.size());'''if debug else' guide.init();')

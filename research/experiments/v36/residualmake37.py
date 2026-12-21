def residual37(track=True):
    add('static void makeCandidates(){',inc('../v37/residual'))
    add(' preferred.assign(N,{',' if(N>=50)atlas.prepare(1./QG_EST);')
    rep('   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','''   if(N<50)return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];
   return atlas.ranked(a,x,false)>atlas.ranked(a,y,false);''')
    rep('   double x=weight[u][v]-alpha*res[u];int t=min(11,n);','   double x=atlas.ranked(u,v,true);int t=min(11,n);')
    add('  int k=count++;\n  while(k&&key[k-1]<value){','  value-=atlas.learn*(atlas.regret[u][v]*r+atlas.direct*reg);')
    add('    if(nn==degree&&rank[nn-1]>=z)continue;', '''    if(d.last<N&&job[j].from<N)z-=atlas.front*(rev?atlas.regret[job[j].from][d.last]:atlas.regret[d.last][job[j].from]);''')
    if track:
        add('  int n=N+1;vector<double>w(n*n,-1.e8);','  double tStart=elapsed();')
        add(' double ranked(int i,int j,bool in){',' double tspent=0;')
        rep('   regret[i][j]=float(clamp(x,-unit,unit));\n  }','''   regret[i][j]=float(clamp(x,-unit,unit));
  }
  tspent+=elapsed()-tStart;''')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"ATLAS %.8f\n",atlas.tspent);''')

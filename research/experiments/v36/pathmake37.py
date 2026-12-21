def pathlaw37(track=True):
    add('static void makeCandidates(){',inc('../v37/pathlaw'))
    add(' preferred.assign(N,{',' if(N>=50)walks.prepare(1./QG_EST);')
    rep('   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','''   auto key=[&](int b){return weight[a][b]-alpha*bid[b]+walks.blend*walks.extra[a][b];};
   return key(x)>key(y);''')
    rep('   double x=weight[u][v]-alpha*res[u];int t=min(11,n);','   double x=weight[u][v]-alpha*res[u]+walks.blend*walks.extra[u][v];int t=min(11,n);')
    add('  int k=count++;\n  while(k&&key[k-1]<value){','''  value+=walks.live*walks.extra[u][v]*r;
  value+=walks.schedule*max(walks.position[u][j]-walks.position[u][i],walks.position[v][i]-walks.position[v][j]);''')
    add('    if(nn==degree&&rank[nn-1]>=z)continue;', '''    if(d.last<N)z+=walks.line*(rev?walks.extra[job[j].from][d.last]:walks.extra[d.last][job[j].from]);''')
    if track:
        add('  const double unit=.001+38*min(.01,q),temp=heat*unit;', '  double start=elapsed();')
        add(' void prepare(double q){',' double elapsed0=0,mse[2]={};')
        rep('   pass(p==rounds-1);','''   double partition=pass(p==rounds-1);
   assert(isfinite(partition));
   if(!p||p==rounds-1)for(int i=0;i<N;i++)mse[!!p]+=abs(occ[i]-1)/N;''')
        rep('    position[i][k]=float(heat*log(.01+v/max(.002,occ[i])));\n   }\n  }','''    position[i][k]=float(heat*log(.01+v/max(.002,occ[i])));
   }
  }
  elapsed0+=elapsed()-start;''')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"PATHLAW %.8f %.8f %.8f\n",walks.elapsed0,walks.mse[0],walks.mse[1]);''')

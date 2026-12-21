def contacts(small=False,compare=False):
 a=inc('recount')
 if small:
  model=Path("posterior_weights.txt").read_text().splitlines()[1].split(',')
  keys=[0,1,2,3,4,5,6,7,18,19,26,27]
  assert len(model)==28 and all(float(x)==0 or k in keys for k,x in enumerate(model))
  a=a[:a.index("    double y=")]+a[a.index("   }\n   preferred"):]
  a=a.replace("  double col[505][12];fill_n(nr,N,0);","  static constexpr double model[]={"+",".join(model[k] for k in keys)+"};")
  a=a.replace("distinct votes.","distinct votes alongside a conditional model of alternative links.")
  a=a.replace("row and column lists","outgoing lists")
  a=a.replace("    double x=.68*freq[cnt]+(1.-.68)*hit[arrivals[u][v]];",'''    double z=sv(u,v)*s.invQG-.002*rv(u,v);
    double reg=z-res[u]-bid[v],inv=1./unit;
    int len=abs(s.pos[u]+1-s.pos[v]);
    float f[]={
     float(z*inv),float(reg*inv),float(max(0.,reg*inv)),float(min(1.,tax[u][v]*inv)),
     float(freq[cnt]),float(hit[arrivals[u][v]]),float(cnt?log(1.+16.*(n-last[u][v])/n):3.5),float(!cnt),
     float(double(len)/N),float(min(1.,.02*len)),float(entry&1),float(entry>>1)
    };
    double x=0;for(int j=0;j<12;j++)x+=model[j]*f[j];''').replace('.43','.53')
 if not compare:
  add('static void rerank(const State&s,int u)','static float advice0[505][505]={};')
  add('  int k=count++;\n  while(k&&key[k-1]<value){','  value+='+('.56'if small else '.52')+'*advice0[u][v];')
  add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&8191))observed.sample(s,frac,shortlist);')
 add('static void anneal(State&s,RNG&rng,double deadline',a)

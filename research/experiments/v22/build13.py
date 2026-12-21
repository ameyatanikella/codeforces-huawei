from pathlib import Path
s=Path("base.cpp").read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
def insert(a,b):rep(a,b+'\n'+a)
insert('static void makeCandidates(',Path('prices.inc').read_text().replace('beta','mixPrice'))
rep(' makeCandidates();',' edgePrices(1./QG_EST);\n makeCandidates();')
rep('return wEdge(a,x)>wEdge(a,y);','return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];')
insert('static void rerank(',Path('gate.inc').read_text())
rep('  int entry=((penV', '''  int y=s.at(i+1),z=s.at(j+1),x=s.at(i-1);
  int L=min(i,j),R=max(i,j);
  int left=pushL[R]-pushL[L],right=pushH[R]-pushH[L];
  double pv=i<j?right:left,pu=i<j?left:right;
  int w=i+(i<j),h=j-(i<j);
  auto q=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
  penV+=scale*(shove*min(4.,pv)+lockstep*(w<boundL[v]||w>boundH[v]))+recoil*(q(v,z)-q(v,y)-q(p,z));
  penU+=scale*(shove*min(4.,pu)+lockstep*(h<boundL[u]||h>boundH[u]))+recoil*(q(x,u)-q(p,u)-q(x,y));
  int entry=((penV''')
rep('  double value=join-0.52*lost-min(penV,penU)-scale*(0.25*abs(i-j)/N);', '''  double value=join-gammaX*(p<0?0:lost-res[p])-(1-gammaX)*alpha*bid[v]-min(penV,penU)-scale*localcost*abs(i-j)/N;''')
rep('  if(v==preferred[u].front())value+=1.2*scale;', '  if(v==preferred[u].front())value+=damp*scale;')
rep('   v-max(v,BESTV[a]),a', '   v-max(v,BESTV[a])-gammaX*bid[b],a')
rep('sv(a,c)*s.invQG-0.002*rv(a,c)','sv(a,c)*s.invQG-0.002*rv(a,c)-gammaX*bid[c]')
fast=Path('quick.inc').read_text()
i=fast.index(' uint32_t w1=')
j=fast.index(' m.dC=',i)
fast=fast[:i]+''' uint32_t p=junction[i][D]+junction[j][C]+junction[k][A],q=junction[i][A]+junction[j][D]+junction[k][C];
 m.dGi=int(p&524287)-int(q&524287);
 m.dEi=int(p>>19)-int(q>>19);
'''+fast[j:]
fast=fast.replace('junction[u][v]=sr(u,v);','junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);')
insert('static void anneal(',fast)
insert(' const bool adapt=', ''' const int speed=atoi(envs("SPEED","14"));
 const double full=atof(envs("SOFT",".94")),fee=atof(envs("FEE",".7")),target0=atof(envs("WT",".28"));
 damp=atof(envs("DAMP",".32"));localcost=atof(envs("LOCAL",".25"));shove=atof(envs("SHOVE",".026"));lockstep=atof(envs("LOCK",".2"));recoil=atof(envs("REC",".1"));
 extended=1;
 if(heat>.5&&N>=50)edgePrices(1./max(1.,Qsum+s.G));''')
rep(' bool soft=mainPass',' if(shortlist)initQ(shortlist);\n bool soft=mainPass')
rep('    if((iters&8191)==0)updateCoalitions(s,rng);','    if((iters&8191)==0){updateCoalitions(s,rng);corridor(s);}')
rep('     rerank(s,(u+1)%N);','     rerank(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);')
rep('price=1.0+extra','price=1.0+fee*extra')
rep('double u=frac/0.85;', 'double u=frac/full;')
rep('control*exp(.10*(.18-feasibleSamples/32.0)),.10,3.0','control*exp(.10*(target0*.18-feasibleSamples/32.0)),.04,4.0')
rep('  if(!propose(s,rng,m,shortlist))continue;', '''  if(shortlist&&int(rng.s>>60)<speed){if(!quick(s,rng,m))continue;}
  else if(!propose(s,rng,m,shortlist))continue;''')
rep(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)

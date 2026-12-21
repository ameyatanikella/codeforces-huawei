from rook import *
def fly(s):
 s=s[:s.index('static int invK')] +s[s.index('// Each recursion level'):]
 s=s.replace('static int oldP=2,', (d/'wings.inc').read_text()+'\nstatic int oldP=2,')
 s=s.replace(' if(heat>.5&&N>=50)edgePrices', ' wings.mode=atoi(envs("MODE","1"));\n if(heat>.5&&N>=50)edgePrices')
 s=s.replace('    if((iters&8191)==0)updateCoalitions(s,rng);', '    if((iters&8191)==0){updateCoalitions(s,rng);wings.watch(s);}')
 s=s.replace('     rerank(s,u);\n     rerank(s,(u+1)%N);', '''     for(int t=0;t<2;t++){
      int v=(u+t)%N;
      if(wings.mode&1)wings.order(s,v,true);
      if(wings.mode&2)wings.order(s,v,false);else rerank(s,v);
     }
     ''')
 s=s.replace(' int y=s.pos[v];if(y==x||y==x+1)return false;', ' int y=s.pos[v];if(y==x||y==x+1)return false;')
 s=s.replace(' int y=s.pos[v];\n if(y==x||y==x+1)return false;', ''' if((wings.mode&64)&&(e>>16)&&(r&128)){
  v=u;e=wings.pick[v][(r>>35)&31];u=e&65535;x=s.pos[u];
 }
 int y=s.pos[v];
 if(y==x||y==x+1)return false;''')
 s=s.replace(' int j=s.pos[v];if(i==j||i-1==j)return false;', ''' if((wings.mode&64)&&(e>>16)&&(a&128)){
  v=u;e=wings.pick[v][a>>35&31];u=e&65535;i=s.pos[u]+1;
 }
 int j=s.pos[v];if(i==j||i-1==j)return false;''')
 return s
if __name__=='__main__':(b/'wings.cpp').write_text(fly(rook()))

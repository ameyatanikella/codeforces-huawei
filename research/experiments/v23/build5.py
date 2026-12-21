from pathlib import Path
exec(Path('setup_four.py').read_text().split("if __name__")[0].split("Path('lab.cpp')")[0])
insert('static void anneal(',Path('cross.inc').read_text().replace(',nx,',','))
insert(' const bool adapt=', ''' scan=atoi(envs("SCAN","3"));term=atof(envs("TERM",".6"));
 double qq=1./QG_EST;edgeScale=29000/(qq*100+.002);
 for(int i=0;i<N;++i){
  xc[i]=0;
  for(int j=0;j<N;++j)merit[i][j]=int(edgeScale*(qq*sv(i,j)-.002*rv(i,j)));
 }
 edgeScale*=INV_B;''')
rep('rerank(s,(u+1)%N);','rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);')
rep('if(!four(s,rng,m,width,bias))','if(!((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))')
s=s.replace('0.85;', '.94;').replace('.18-feasibleSamples','.04-feasibleSamples')
s=s.replace('beta','bPrice').replace('envs("SOFT",".85")','envs("SOFT",".955")').replace('envs("CH","1")','envs("CH",".16")')
Path('lab.cpp').write_text(s)

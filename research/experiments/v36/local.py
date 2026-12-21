exec(open("avoid.py").read())
cut(' int stay[32768]', '};\nstatic Memory mem;', ''' int visited[505][505]={};
 int match=atoi(envs("MATCH","3")),warm=atoi(envs("WARM","1")),strict=atoi(envs("STRICT","1"));
 int rout=0;
 bool take(const State&s,const Move&m){
  if(!on)return true;
  int a=m.a,b=m.b,c=m.c+1;
  int x=a?s.p[a-1]:N,y=s.p[c-1],p=s.p[a],q=c==N?N:s.p[c];
  auto marked=[&](int u,int v){int k=visited[u][v];return k&&k+age>=tick;};
  int old=0;
  if(m.type==1)old=marked(x,y)+marked(y,s.p[a+1])+marked(s.p[c-2],p)+marked(p,q)-1;
  else if(m.type==2)old=marked(x,s.p[m.j])+marked(y,s.p[b])+marked(s.p[m.j-1],p)+marked(s.p[b-1],q)-1;
  else old=marked(x,s.p[b])+marked(y,p)+marked(s.p[b-1],q);
  ++entered;
  if(old>=match&&int(((uint64_t(entered)*0x877413419c11423full)>>58))>=leak){
   hits++;return false;
  }
  ++tick;
  auto remember=[&](int j){visited[j?s.p[j-1]:N][j<N?s.p[j]:N]=tick;};
  remember(a);remember(c);
  if(m.type==1){remember(a+1);remember(c-1);}
  else{remember(b);if(m.type==2)remember(m.j);}
  return true;
 }
 void norm(const State&s){
  if(on&&warm){
   for(int j=1;j<N;++j)visited[s.p[j-1]][s.p[j]]=tick;
  }
 }
''')
rep('int tick=1,age=atoi(envs("AGE","512"))','int tick=1,age=atoi(envs("AGE","24"))')
rep('      ++accepted;if(!win.total)offerBest(s);','      ++accepted;mem.norm(s);if(!win.total)offerBest(s);')
rep('   if(adapt&&iters&&(iters&8191)==0){','   if(!(iters&8191))mem.norm(s);\n   if(adapt&&iters&&(iters&8191)==0){')

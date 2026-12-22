from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
q=Path('research/experiments/v80/merge.inc').read_text()
q=q.replace('int count=0;', 'int count=0,changed=0,attempts=0;').replace('int mode){','''int mode,WindowPenalty&win,double pressure,double price,double temp,double noise){
  attempts++;
  int len=min(N,atoi(envs("SPACE","96")));
  int L=r.range(N-len+1),R=L+len;
  unsigned salt=r.next();
  ''').replace('k0=r.range(N)','k0=L+r.range(len)').replace('={0,N,0,N', '={0,N,0,N').replace('={0,N,0,0,0,0,0,0}', '={0,L?s.p[L-1]:N,0,0,0,0,0,0}')
q=q.replace('for(int i=0;i<N;){','for(int i=L;i<R;){').replace('while(e<N','while(e<R').replace('if(group[v]!=a)','if(s.pos[v]>=L&&group[v]!=a)').replace('lo[u]+e-j','lo[u]-8+e-j').replace('hi[u]+e-j','hi[u]+8+e-j').replace('0,N,p.w','0,N,p.w')
q=q.replace('-(g>>19)*.000002;', '-(g>>19)*.000002+noise*temp*shock[(salt^(unsigned(u*509+v)*2654435761u))>>16];').replace('int k=t[0]', 'int k=L+t[0]').replace('u.price*INV_B;', '''u.price*INV_B*price;
    int pen=0;
    for(int a=s.pos[u.r],pos=k-1;a>=s.pos[u.l];a--,pos--){
     int y=s.p[a];pen+=win.multiplier[y]*WindowPenalty::distance(y,pos);
    }
    d.v[b]-=pressure*pen;''')
q=q.replace('int side=z.v[1]>z.v[0],k=N;', 'int v=R<N?s.p[R]:N;int side=z.v[1]+w(t[1][n[1]].r,v)>z.v[0]+w(t[0][n[0]].r,v),k=R;').replace('while(k){','while(k>L){')
q=q.replace('if(p!=s.p&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12&&validOrder(p)){\n   s.init(p);offerBest(s);return true;', '''if(p!=s.p&&fullCost(p)<=B){
   int pen=0,c=0;
   for(int i=L;i<R;i++){
    pen+=win.multiplier[p[i]]*WindowPenalty::distance(p[i],i)-win.D[i];
    c+=s.at(s.pos[p[i]]+1)!=(i+1<N?p[i+1]:-1);
   }
   if(scoreF(p)-s.F()-(price-1)*(fullCost(p)-s.cost)*INV_B-pressure*pen+temp*coins[r.next()&4095]<=0)return false;
   if(getenv("CHECK82")){
    vector<int>at(N);
    for(int i=0;i<N;i++)at[p[i]]=i;
    for(int i=0;i<N;i++)for(int u:pred[i])if(at[u]>=at[i])abort();
   }
   s.init(p);win.init(s);win.total+=pen;
   for(int i=0;i<N;i++)win.prefix[i+1]=win.prefix[i]+win.D[i];
   changed+=c;count++;
   if(!win.total)offerBest(s);return true;''')
s=s.replace('static void anneal(',q+'\nstatic void anneal(')
s=s.replace(' double nextMerge=.625;', ''' static Weave wv;
 int every=atoi(envs("FREQ","4096"));double jitter=atof(envs("JIT","0.5"));
 RNG local(rng.s^0x21ab8);
 double nextMerge=.625;''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>.08&&frac<.975&&!(iters&(every-1))&&wv.run(s,local,local.range(4),win,pressure,price,1/invT,jitter))++accepted;
   if(soft&&dual.mode''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("CHECK82"))fprintf(stderr,"%ld %d %d %d\\n",iters,wv.attempts,wv.count,wv.changed);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v82.cpp').write_text(s)

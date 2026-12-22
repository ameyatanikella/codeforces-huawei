from workshop import *
def make(z):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 core=(d/'tangent.inc').read_text();features=(d/'tangent.features').read_text()
 sub('static double rent;',core+'\nstatic double rent;')
 sub('static void rerank(const State&s,int u){','''static void rerank(const State&s,int u){
 auto &tg=tangent.catalog[u];tg.n=0;tangent.refreshed[u]=tangent.it;''')
 sub('  int k=count++;\n  while(k&&key[k-1]<value){',features+'''
  static_assert(size(tangentInput)==Tangent::K);
  auto &target0=tg.f[tg.n++];
  target0.entry=entry;copy_n(tangentInput,Tangent::K,target0.x);
  int k=count++;
  while(k&&key[k-1]<value){''')
 sub('  e=v;\n }\n int y=s.pos[v];','  e=v;\n }else{tangent.draw(s,u,e,0);v=e&65535;}\n int y=s.pos[v];')
 sub('  e=v;\n }\n int j=s.pos[v];','  e=v;\n }else{tangent.draw(s,u,e,1);v=e&65535;}\n int j=s.pos[v];')
 sub('static void initQ(unsigned sh){','static void initQ(unsigned sh){tangent.clear();')
 sub(' for(;;iters++){',''' if(getenv("TRIAL_FILE")){
  tangent.file=fopen(getenv("TRIAL_FILE"),"wb");if(!tangent.file)abort();
 }
 for(;;iters++){
  tangent.finish(s,accepted);
  if(!(iters&255))tangent.step(s,accepted,iters,fraction);''')
 sub('purse.reset();closeWindows();',''' if(tangent.file){
  fclose(tangent.file);
  fprintf(stderr,"tangent %ld %ld %d %d\\n",iters,accepted,tangent.trials,tangent.emitted);
 }
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 save('tangent',safe(make(dunlin())))

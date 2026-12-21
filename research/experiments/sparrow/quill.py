from vireo import *
def build(z):
 def swap(a,rep,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a))
  z=z.replace(a,rep)
 swap('static bool retried;', (d/'quill.inc').read_text()+'\nstatic bool retried;')
 swap(' if(depth==prevDepth)retried=false;', ' if(journal0.testing)journal0.steps++;\n if(depth==prevDepth)retried=false;')
 swap('reply.write(', 'if(!journal0.testing)reply.write(',3)
 swap('dead[arg1][arg2]=tick;', 'if(journal0.testing)journal0.remember(dead[arg1][arg2]);dead[arg1][arg2]=tick;')
 swap('cell={index,tide.at,budget};', 'if(journal0.testing)journal0.remember(cell);cell={index,tide.at,budget};')
 teacher=(d/'teacher.inc').read_text()
 s=teacher.index('  int A=m.a')
 e=teacher.index('  Point p{};',s)
 key=teacher[s:e].replace('double trial[38]', 'double trial[48]').replace('double(depth>0)};', '''double(depth>0),
   clamp((raw+coin-bump)/scal,-2.,2.),clamp(bump/scal,-1.,1.),
   clamp(qo+h0,-.23,.23),clamp(h0-.74,0.,1.),clamp((raw+coin-bump)/scal+h0,-.23,.23),
   max(-.2,min(.2,qo+.68*h0)),clamp(qo+mx,-1.,1.),clamp(qo+h0+h1,-.4,.4),
   double((i!=N&&j!=N)&&reply.mem[i][j].way[0].when),double(chronicle.active)};''')
 key=key[:key.index('  double gate=')]+key[key.index('  double mx='):]
 code='''struct Quill{
 struct Item{
  float keep,win,legal,miss,spent,levels,delta,rawF,links,output;
  float x[48];
 };
 FILE *fp=nullptr;RNG sample{492763451};
 int count=0,real=0,hyp=0,compared=0;
 bool checking=false,expected=false;
 void init(){
  if(getenv("TRIAL_FILE"))fp=fopen(getenv("TRIAL_FILE"),"wb");
 }
 void see(State&s,WindowPenalty&w,const Move&m,double coin,double price,double pressure,double raw,double frac,int depth,double bump,double invT,bool chosen){
  checking=false;
  if(!fp||((sample.next()>>31)&127)||!isfinite(raw)||raw+coin<bump-1.78*scal||!precedenceBlock(s,m))return;
  int old=w.before(m);
  int d=w.delta(s,m,old,[](int){return false;});
  if(d>=w.forbidden)return;
  unsigned id=memo.mark(s,m);
  auto&cell=memo.saved[id>>16];
  bool cached=cell.when&&cell.key==id&&tide.at-cell.when<4800&&raw+coin<=cell.room;
''' +key+'''
  Item q{};
  q.keep=chosen;q.miss=cached;
  for(int ix=0;ix<48;ix++)q.x[ix]=trial[ix];
  int keepDepth=prevDepth;bool keepRetry=retried;
  State probe=s;WindowPenalty win=w;
  journal0.begin();prevDepth=depth;
  auto begin=chrono::steady_clock::now();
  expected=chainStep(probe,win,m,raw+coin,price,pressure,depth);
  q.spent=chrono::duration<double,micro>(chrono::steady_clock::now()-begin).count();
  q.levels=journal0.steps;q.win=expected;
  journal0.finish();prevDepth=keepDepth;retried=keepRetry;
  if(expected){
   q.rawF=(probe.F()-s.F())/scal;
   q.delta=(probe.F()-s.F()-(price-1.)*(probe.cost-s.cost)*INV_B-pressure*(win.total-w.total))/scal;
   q.legal=!win.total;q.output=(probe.F()-BEST_F)/scal;
   for(int i=0;i<N;i++)q.links+=s.at(s.pos[i]+1)!=probe.at(probe.pos[i]+1);
   if(!win.total&&(!validOrder(probe.p)||probe.cost>B))abort();
   if(chosen)real++;else hyp++;
  }
  if(fwrite(&q,sizeof(q),1,fp)!=1)abort();
  ++count;checking=chosen;
 }
 void check(bool outcome){
  if(checking){if(outcome!=expected)abort();checking=false;++compared;}
 }
 void show(long it){
  if(fp){fclose(fp);fp=nullptr;fprintf(stderr,"quill %ld %d %d %d %d\\n",it,count,compared,real,hyp);}
 }
} quill;
'''
 swap('static void anneal(',code+'\nstatic void anneal(')
 swap(' const double curve=0.11,',' quill.init();\n const double curve=0.11,')
 swap('    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump)&&precedenceBlock(s,m)){','''    bool selected=filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump);
    quill.see(s,win,m,coin,price,pressure,d,fraction,fraction>=origin?layers:0,bump,invT,selected);
    if(selected&&precedenceBlock(s,m)){''')
 swap('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     bool okQ=chainStep(s,win,m,d+coin,price,pressure,prevDepth);quill.check(okQ);
     if(okQ){''')
 swap('purse.reset();closeWindows();','quill.show(iters);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 (b/'quill.cpp').write_text(build(vireo()))

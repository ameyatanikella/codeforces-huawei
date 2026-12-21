from build import *
def core(z=None):
 z=z or read('kagu')
 z=rep(z,'static inline bool four(','static inline bool feasibleMove(')
 z=rep(z,'// A pair of cuts gets','// Rotating three cuts')
 z=rep(z,'// Given a directed block, rank','// Rank the incoming','static double shock[65536];\n')
 z=rep(z,'// Enumerate the two boundaries','// Reversing the route')
 z=rep(z,'// Take a candidate arc and carry','struct Drift')
 z=z.replace('m.type==2?fourFeas(s,m):','').replace('if(m.type==2)fourApply(s,m);else ','').replace('m.type==2?fourPrec(s,m):','')
 z=rep(z,'  if(m.type==2){','  if(m.type){')
 z=z.replace('int16_t merit','int16_t merit').replace('xc[i]=0;','').replace('swap(merit[i][j],merit[j][i]);','')
 z=rep(z,' scan=2;term=.6;', ' const double live=')
 z=z.replace(' const int mode=1,width=4,bias=6;','').replace('const int GRate=256;','').replace(' therm=1.18;baseNoise=1;lenG=7;keepG=5;','')
 z=z.replace(' const int fq=15-mode;','').replace(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);','')
 z=rep(z,'   if(soft&&frac>=archStart','   if(mainPass&&shortlist&&frac>=.08')
 z=z.replace('pairCuts(s,u);pairCuts(s,(u+1)%N);','')
 z=rep(z,'  if(shortlist&&iters%GRate==0){','   if((int)(rng.s>>48&15)<chance){','  if(shortlist && int(rng.s>>60)<15){\n')
 z=rep(z,' uint64_t known[505][8]',' int16_t prev[505]')
 z=z.replace(' double turn=1.,nov=1.,response=1.,switched=-1.;',' double response=1.;').replace('int dif=0,add=0,dist=0;','int dif=0,dist=0;')
 z=rep(z,'   uint64_t &row=known[u][v/64]', '   dif+=')
 z=z.replace('add+=!(row&h);row|=h;','')
 z=rep(z,'  turn+=.2*','  double movement=')
 z=rep(z,'  double detect=nov;', ' }\n} flow;')
 z=rep(z,'  for(int a=0;a<N;a++){\n   flow.known[a][N/64]', ' }\n flip(s);flip(BEST);')
 return z
def light(z):
 z=one(z,' if(N>1)seeds.push_back({\n  "sidney"', ' bool light=N>60&&validOrder(edf)&&fullCost(edf)<=B;\n if(!light&&N>1)seeds.push_back({\n  "sidney"')
 z=z.replace('if(N>1&&N<=600)','if(!light&&N>1&&N<=600)').replace('if(N>10)jointSeeds','if(!light&&N>10)jointSeeds')
 return z
def cutback(z):
 z=z.replace('mobility>.22*N*N&&M<3*N?.91:.82','mobility>.21*N*N&&M<3*N?.965:.887')
 z=one(z,'double nextMerge=.625;', 'double nextMerge=chronicle.active?.79:.625;')
 z=one(z,'nextMerge+=.085;', 'nextMerge+=chronicle.active?.19:.113;')
 z=one(z,'if(net.n)net.solve(cur,min(TL*.945','if(net.n&&tm<TL*.945)net.solve(cur,min(TL*.945')
 return z
def lean():return cutback(light(core()))
def trial(z):
 return one(z,'purse.reset();closeWindows();','''fprintf(stderr,"a %.4f %ld %ld %.10f ",start,iters,accepted,BEST_F);
 purse.reset();closeWindows();''').replace(' string buf;', ' fprintf(stderr,"f %.10f\\n",BEST_F);string buf;')
if __name__=='__main__':
 for name in sys.argv[1:]:build(name,trial(globals()[name]()))

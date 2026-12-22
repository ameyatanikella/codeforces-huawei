from common import *
def adjust(z=None):
 if z is None:z=base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;','''struct Marginal{
 int mode=0;
 long tried=0,hits=0,blocked=0,offered=0;
 bool known(const State&s,const Move&m,double value)const{
  unsigned stamp=memo.mark(s,m);
  auto&h=memo.saved[stamp>>16];
  return h.when&&h.key==stamp&&tide.at-h.when<4800&&value<=h.room+.024*scal;
 }
} margin0;
static bool retried;''')
 sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false,++margin0.tried;')
 sub('    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});\n    gain+=min(ceiling,weightR*opt);', '''    double wa=weak(xi,yj),wb=weak(xj,yk),wc=weak(xk,yi);
    double opt=max({wa,wb,wc});
    int method=margin0.mode;
    double rebate=wa==opt?relief.rebate[xi][yj]:wb==opt?relief.rebate[xj][yk]:relief.rebate[xk][yi];
    double old=weightR*opt;
    if(method&1)old-=.82*rebate;
    if(method&2)old-=.38*rebate;
    if(method&4)old=.56*opt-.52*rebate;
    if(method&8)old=.36*opt;
    if(method&16)old=.99*(opt-rebate);
    if(method&32)old-=.21*(wa+wb+wc-opt-min({wa,wb,wc}));
    if(method&64)old-=.19*clamp(double(h.dC)*price*INV_B,-scal,scal);
    if(method&128)old-=.12*scal*min(1.,.02*(D-L));
    if(method&256)old-=.44*max(0.,opt+gain);
    if(method&1024){
     double raw=wa+wb+wc;
     double mn=min({wa,wb,wc}),md=raw-opt-mn;
     double weakest=min({weak(xi,yi),weak(xj,yj),weak(xk,yk)});
     double x=opt+gain;
     old=.396*opt+.36*md+.345*mn-.248*weakest+.16*clamp(double(h.dC)*price*INV_B,-scal,scal)
       -rebate+.56*x-.416*min(0.,x)+.12*min(0.,md+gain)-.324*max(0.,md)
       -.29*min(.35*scal,opt)-.283*min(.30*scal,md);
    }
    gain+=min(ceiling,old);
    if(!depth&&gain>0)continue;''')
 # At zero depth an unclosed link must never proceed. Baseline limit is zero
 # and raw is nonpositive on entry to the branch. Keep the invariant explicit.
 sub('    if(!depth&&gain>0)continue;', '    if(!depth)continue;')
 sub('    // Pass the uncredited score down.', '''    ++margin0.offered;
    if((method&512)&&margin0.known(s,h,val)){
     ++margin0.blocked;continue;
    }
    // Pass the uncredited score down.''')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  margin0.mode=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++margin0.hits;''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"marginal %ld %ld %ld %ld %ld\n",iters,margin0.tried,margin0.hits,margin0.offered,margin0.blocked);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 n='lkonce';write(n,adjust());cc(n)
 modes=[0,1,2,4,8,16,33,65,129,257,512,513,516,545,1024,1536]
 tag='lkonce_a'
 trial(tag,'balance6',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15'],2.67,18083)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a/1e3,2)for a in map(st.mean,zip(*vals))])
 report([tag])

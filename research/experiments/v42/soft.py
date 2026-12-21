"""Optimize the current walk through its own recent prefix sets at current prices."""
from front import base,root,change
from fusion import fast,geometry
def transform(s,conf=None):
    settings=dict(when=.36,step=.06,depth=640,mix=.0,heat=.0,press=1.,warp=0.,prior=0,early=.34,goal=2.09)
    decl=[]
    for k,v in settings.items():
        t,f=('int','atoi') if type(v)==int else ('double','atof')
        if conf is None:decl.append(f'static const {t} a_{k}={f}(envs("U_{k.upper()}","{v}"));')
        else:decl.append(f'static constexpr {t} a_{k}={conf.get(k,v)};')
    s=change(s,'struct Trellis{','\n'.join(decl)+'''
static long snaps,changes42,legs;
struct Trellis{''')
    s=change(s,'void solve(State&s,double stop,int offset=0){','''void solve(State&s,double stop,int offset=0,WindowPenalty*win=nullptr,double price=1.,double pressure=0.,double noise=0.,unsigned seed=0){
  // Both paths pay the same slot prices. Only a live call may finish outside a window.
  auto rent42=[&](int u,int k){return win?pressure*win->multiplier[u]*win->distance(u,k):0.;};
  double bill42=INV_B*price;''')
    s=change(s,'auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;};','''auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002+
   (noise?noise*shock[((seed^unsigned(a*509+b))*0x9e3779b9u)>>16]:0.);};''')
    s=change(s,'carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;', 'carry+=w(prior,ref)-s.PO[k]*PIN[ref]*bill42-rent42(ref,k);')
    s=change(s,'||lo[z]>k||hi[z]<k)continue;', '||WindowPenalty::distance(z,k)>(win?8:0))continue;')
    s=change(s,'val-=from.tokens*PIN[z]*INV_B;', 'val-=from.tokens*PIN[z]*bill42+rent42(z,k);')
    s=change(s,'if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);','''if(!win){
   if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);
   return;
  }
  // Only an explicitly checked complete order may enter the walk.
  int rank[505],sum=0;fill_n(rank,N,-1);
  for(int k=0;k<N;k++){
   int u=ans[k],d=win->distance(u,k);
   if(d>8||rank[u]>=0)return;
   for(int x:pred[u])if(rank[x]<0)return;
   sum+=win->multiplier[u]*d;rank[u]=k;
  }
  State t;t.init(ans);
  if(t.cost>B)return;
  if(!sum)offerBest(t);
  if(t.F()-s.F()-(price-1.)*(t.cost-s.cost)*INV_B-pressure*(sum-win->total)<=1e-12)return;
  ++changes42;
  for(int u=0;u<N;u++)legs+=s.at(s.pos[u]+1)!=t.at(t.pos[u]+1);
  s=std::move(t);
  win->init(s);win->total=sum;
  for(int k=0;k<N;k++)win->prefix[k+1]=win->prefix[k]+win->D[k];''')
    s=change(s,'double nextMerge=.625;', 'double nextMerge=.625,nextSoft=a_when;')
    s=change(s,'double frac=(t-start)*invDur;fraction=frac;','''double frac=(t-start)*invDur;
   if(shortlist)frac+=a_warp*frac*(1-frac)*(1-frac);
   fraction=frac;''')
    s=change(s,'   if(mainPass&&shortlist&&frac>=nextMerge', '''   if(soft&&frac>=nextSoft&&frac<.965&&net.n){
    ++snaps;nextSoft+=a_step;
    net.solve(s,deadline,max(0,net.n-a_depth),&win,price+(1-price)*a_mix,pressure*a_press,a_heat/invT,unsigned(rng.s));
   }
   if((!a_prior||frac>.89)&&mainPass&&shortlist&&frac>=nextMerge''')
    s=change(s,'nextMerge+=.085;','nextMerge=frac+.085;')
    s=change(s,'factor=2.09,','factor=a_goal,')
    s=change(s,'origin=.34;', 'origin=a_early;')
    s=change(s,'closeWindows();\n offerBest(s);','''closeWindows();
 fprintf(stderr,"stats %ld %ld %ld // it %ld\\n",snaps,changes42,legs,iters);
 offerBest(s);''')
    return s
if __name__=='__main__':
    f=root/'bin/v42_study'
    (f/'soft.cpp').write_text(transform(fast(geometry(base))))

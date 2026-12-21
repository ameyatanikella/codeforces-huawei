"""Adapt the third-cut sampler to the true positions of both ends."""
from front import base,root,change
def transform(src,conf=None):
    s=src
    settings=dict(credit=0.,strength=0.,chance=8,heat=1.,early=.25,degree=4,guard=1,focus=0,head=0,only=0)
    decl=[]
    for k,v in settings.items():
        t,f=('int','atoi') if type(v)==int else ('double','atof')
        if conf is None:decl.append(f'static const {t} b_{k}={f}(envs("B_{k.upper()}","{v}"));')
        else:decl.append(f'static constexpr {t} b_{k}={conf.get(k,v)};')
    s=change(s,'static int oldP=', '\n'.join(decl)+'''
static long count42,ok42,take42;
static double phase42;
static int oldP=''')
    s=change(s,'const int chance=8, GRate=256;','const int chance=b_chance, GRate=256;')
    s=change(s,'multiK=4;nShift=GAP;','multiK=b_degree;nShift=GAP;')
    s=change(s,';fraction=frac;', ';fraction=frac;phase42=frac;')
    s=change(s,''' {
  if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;
 }''','')
    s=change(s,' int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],A=', ''' // Backward requests place the two agents on opposite sides of
 // the new internal boundary, which depends on the third cut.
 int dst=left?(side?x+1:y):x+1+y-b;
 if(!b_guard)dst=left?dst:(side?x:y+1);
 if(WindowPenalty::distance(side?v:u,dst-!side)>8)return false;
 int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],A=''')
    s=change(s,' if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;', ''' if(i<j||!b_guard){
  if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;
 }''')
    s=change(s,' if(mn>mx)return false;\n int k=side?min(mx,j+gap):max(mn,i-gap);',''' // For a backward request the head goes to i+j-k and the tail
 // to i+j-k-1. Intersect both windows before sampling any cut.
 if(i>j&&b_guard){
  mn=max(mn,i+j-8-min(hi[v],hi[u]+1));
  mx=min(mx,i+j+8-max(lo[v],lo[u]+1));
 }
 if(mn>mx)return false;
 int k=clamp(side?j+gap:i-gap,mn,mx);''')
    s=change(s,' double th=1/invT,best=0;', ''' double th=1/invT,best=-1e100;
 const double temp=phase42>=b_early?b_credit:0.;
 const double cap=b_strength*(.001+38*s.invQG);''')
    s=change(s,'  if(w>mx||w<mn)w=side?mn+t-1:mx-t+1;','''  if(w>mx||w<mn){
   if(!b_guard)w=side?mn+t-1:mx-t+1;
   else{
    if(t>mx-mn)break;
    w+=side?mn-mx-1:mx-mn+1;
   }
  }''')
    s=change(s,'''  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }''','''  if(z>0){
   carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }
  if(temp>0&&z+temp*coin+cap>max(0.,best)){
   double bonus=0;
   if(b_strength>0.){
    auto freeGap=[&](int A,int D){
     if(A==N||D==N)return 0.;
     uint32_t e=junction[A][D];
     return res[A]+bid[D]-(e&524287)*scale+(e>>19)*2e-6;
    };
    bonus=min(cap,.8*max(freeGap(y,d),freeGap(o,x)));
   }
   double val=z+temp*coin+bonus;
   if(val>max(0.,best)){
    best=val;carry=coin*b_heat;kept=w;m.dGi=dg;m.dEi=dr;
    if(b_only)break;
   }
  }''')
    s=change(s,'int old=w.before(m);','++count42;int old=w.before(m);')
    s=change(s,'if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','++ok42;if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      ++take42;')
    s=change(s,'closeWindows();\n offerBest(s);','''closeWindows();
 fprintf(stderr,"stats %ld %ld %ld // root %ld\\n",count42,iters,take42,ok42);
 offerBest(s);''')
    return s
if __name__=='__main__':
    (root/'bin/v42_study/batch.cpp').write_text(transform(base))

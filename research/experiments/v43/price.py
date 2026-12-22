"""Reprice proposed links from the live token and position profiles. No score changes."""
from pathlib import Path

root=Path(__file__).resolve().parents[3]
text=(root/'research/sources/former_names/solver_v38_original.cpp').read_text()

def transform(src, strength=None, anchor=None, step=None):
    def edit(old,new):
        nonlocal src
        assert src.count(old)==1,old
        src=src.replace(old,new)
    def num(x,key,d):
        return f'atof(envs("P_{key}","{d}"))' if x is None else repr(float(x))
    pos='static void edgePrices(double t){'
    edit(pos,r'''// For placing u at cut k, the part of its interaction bill that varies
// with k is PO[k]*PIN[u] - PP[k]*O[u]. Its own pair cancels when crossed.
// Summarize the cheapest position in each band for either role in a link.
// Distance to a live legal slot and displacement are proposal costs only.
struct LivePrice{
 alignas(32) short left[505][16],right[505][16];
 double factor=0;
 void reset(const State&s,double strength,double anchor){
  double unit=.001+38*min(.01,s.invQG);
  factor=unit*strength/1024;
  for(int u=0;u<N;u++){
   int x=s.pos[u],l=lo[u],h=hi[u];
   for(int v:pred[u])l=max(l,s.pos[v]+1);
   for(int v:succ[u])h=min(h,s.pos[v]-1);
   if(l>h)l=h=x;
   double t[505],best=1.e30;
   for(int k=0;k<N;k++){
    int j=clamp(k,l,h);
    t[k]=(s.PO[j]*PIN[u]-s.PP[j]*O[u])*INV_B+
         unit*(anchor*abs(k-x)/N+.13*abs(j-k));
    best=min(best,t[k]);
   }
   auto a=left[u],b=right[u];
   fill_n(a,16,short(16000));fill_n(b,16,short(16000));
   for(int k=0;k<N;k++){
    short z=short(min(16000.,(t[k]-best)*(1024/unit)));
    int i=k*16/N,j=max(0,k-1)*16/N;
    a[i]=min(a[i],z);b[j]=min(b[j],z);
   }
  }
 }
 double charge(int u,int v)const{
  if(!factor)return 0.;
  int z=3072;
  for(int k=0;k<16;k++)z=min(z,left[u][k]+right[v][k]);
  return z*factor;
 }
} bandPrice;

'''+pos)
    edit('t-.002*rv(u,v)-toll*tax[u][v]:-1e9;','t-.002*rv(u,v)-toll*tax[u][v]-bandPrice.charge(u,v):-1e9;')
    edit(' double nextMerge=.625;',f''' double repricing=.12;
 const double liveStrength={num(strength,'LIVE','.62')},stayPrice={num(anchor,'ANCHOR','.42')},refreshRate={num(step,'STEP','.145')};
 double nextMerge=.625;''')
    edit('   if(soft&&dual.mode&&frac>=dual.start',r'''   if(soft&&liveStrength&&frac>=repricing&&frac<.92){
    repricing=frac+max(.035,refreshRate);
    bandPrice.reset(s,liveStrength,stayPrice);
    edgePrices(1./max(1.,Qsum+s.G));
    makeCandidates();
    prepareIncoming();
    for(int a=0;a<N;a++){rerank(s,a);fillQ(a,shortlist);}
   }
   if(soft&&dual.mode&&frac>=dual.start''')
    return src

if __name__=='__main__':
    out=root/'bin/v43_study/price.cpp'
    out.parent.mkdir(parents=True,exist_ok=True)
    out.write_text(transform(text))

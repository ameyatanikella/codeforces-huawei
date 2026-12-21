"""Use the existing walk as a local kernel for related routes."""
from front import base,root,change
def make(src=base,conf=None):
    opts=dict(count=3,steps=32768,begin=.25,end=.90,heat=.35,cross=12,keep=3.0,replace=.35)
    settings=[]
    for k,v in opts.items():
        typ='int' if type(v)==int else 'double'
        if conf is None:
            arg=('atoi' if typ=='int' else 'atof')+'(envs("POP_'+k.upper()+'","'+str(v)+'"))'
            settings.append(' const '+typ+' P_'+k+'='+arg+';')
        else:
            settings.append(' static constexpr '+typ+' P_'+k+'='+str(conf.get(k,v))+';')
    src=change(src,' double nextMerge=.625;', ' double nextMerge=.625;\n'+'\n'.join(settings)+'''
 // Replicas share the move tables and trajectory history. Each keeps its own
 // route. All replica comparisons use today's prices and window charges.
 State island[6],child;
 int pop=0,id=0;
 double heatScale=1.;
 RNG gen(rng.s^0x9F397A9ULL);
 auto exchange=[&](double t){
  if(t<P_begin||(t>=P_end&&!pop))return;
  if(!pop){
   pop=P_count;
   for(int j=0;j<pop;j++)island[j]=s;
  }
  island[id]=s;
  if(++id==pop||t>=P_end){
   id=0;
   auto value=[&](const State&x){
    int p=0;
    for(int k=0;k<N;k++){
     int v=x.p[k],d=win.distance(v,k);
     if(d>8)return -1e30;
     p+=win.multiplier[v]*d;
    }
    return x.F()-(price-1)*x.cost*INV_B-pressure*p;
   };
   double f[6];
   int best=0,worst=0;
   for(int i=0;i<pop;i++){
    f[i]=value(island[i]);
    if(f[i]>f[best])best=i;
    if(f[i]<f[worst])worst=i;
   }
   if(best!=worst&&gen.uni()<P_replace&&
      (f[best]-f[worst])*invT>P_keep){
    island[worst]=island[best];f[worst]=f[best];
    ++clones;
   }
   // Fix a receiver interval and reorder only its agents as in a donor.
   // Reject illegal external placements before comparing the exact objective.
   for(int q=0;q<P_cross;q++){
    int a=gen.range(pop),b=(a+1+gen.range(pop-1))%pop;
    auto&x=island[a];auto&y=island[b];
    int len=min(N,5+gen.range(min(128,N))),l=gen.range(N-len+1),h=l+len;
    auto p=x.p;
    int k=l;
    for(int v:y.p)if(x.pos[v]>=l&&x.pos[v]<h)p[k++]=v;
    if(p==x.p)continue;
    child.init(p);
    if(child.cost>B)continue;
    double v=value(child);
    if(v<=f[a]+1.e-12)continue;
    bool ok=true;
    for(int j=l;j<h;j++)for(int u:succ[p[j]])if(child.pos[u]<=j)ok=false;
    if(!ok)continue;
    ++crosses;
    x=child;f[a]=v;
    if(v>f[best])best=a;
    if(validOrder(p))offerBest(child);
   }
   if(best)swap(island[0],island[best]);
   if(t>=P_end)pop=0;
  }
  s=island[id];
  if(pop&&P_heat)heatScale=1.+P_heat*(double(id)/(pop-1)-.5);
  else heatScale=1.;
  win.init(s);
  for(int k=0;k<N;k++){
   win.prefix[k+1]=win.prefix[k]+win.D[k];hist[s.p[k]]=s.at(k+1);
  }
  win.total=win.prefix[N];
  if(!win.total)offerBest(s);
  ++rotations;
 };
''')
    src=change(src,' State island[6],child;', ' long clones=0,rotations=0,crosses=0;\n State island[6],child;')
    src=change(src,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   if(soft&&iters&&!(iters&(P_steps-1)))exchange(frac);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*heatScale);''')
    src=change(src,' BADN=0;\n}', ' BADN=0;\n fprintf(stderr,"stats %ld %ld %ld\\n",rotations,clones,crosses);\n}')
    if conf is not None:
        src=src.replace(' long clones=0,rotations=0,crosses=0;\n','').replace('    ++clones;\n','').replace('    ++crosses;\n','').replace('  ++rotations;\n','')
        src=change(src,' fprintf(stderr,"stats %ld %ld %ld\\n",rotations,clones,crosses);\n','')
    return src
if __name__=='__main__':(root/'bin/v43_study/pop.cpp').write_text(make())

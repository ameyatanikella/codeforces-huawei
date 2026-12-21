"""Soft capacity constraints over the live insertion prices."""
from front import change,base,root
import price
def transform(src=base,conf=None):
    def param(k,d):
        if conf is None:return f'atof(envs("T_{k.upper()}","{d}"))'
        return str(conf.get(k,d))
    s=price.transform(src,*([None]*3 if conf is None else [conf.get('live',.48),conf.get('anchor',.5),conf.get('step',.2)]))
    s=change(s,' double factor=0;',''' double factor=0;
 double from[505][16],to[505][16];''')
    s=change(s,'factor=unit*strength/1024;',f'''double tau={param('temp',.20)},damping={param('damp',.82)};
  factor=2.*tau*unit*strength;''')
    s=change(s,''' }
 double charge(int u,int v)const{
  if(!factor)return 0.;
  int z=3072;
  for(int k=0;k<16;k++)z=min(z,left[u][k]+right[v][k]);
  return z*factor;
 }''','''  // Scale the distribution over bands to respect their capacities.
  // Keep the same dual price for both endpoints of a proposed link.
  double price[16]={},cap[16]={};
  for(int i=0;i<N;i++)cap[i*16/N]++;
  auto profile=[&](short *v,double *out){
   double sum=0;
   for(int k=0;k<16;k++){
    out[k]=exp(-v[k]/(1024*tau)-price[k]);
    sum+=out[k];
   }
   for(int k=0;k<16;k++)out[k]/=sum;
  };
  for(int iter=0;iter<10;iter++){
   double mass[16]={};
   for(int u=0;u<N;u++){
    profile(left[u],from[u]);
    for(int k=0;k<16;k++)mass[k]+=from[u][k];
   }
   for(int k=0;k<16;k++)price[k]=clamp(price[k]+damping*log((mass[k]+.01)/(cap[k]+.01)),-24.,24.);
  }
  for(int u=0;u<N;u++){
   profile(left[u],from[u]);profile(right[u],to[u]);
   for(int k=0;k<16;k++){
    from[u][k]=sqrt(from[u][k]);
    to[u][k]=sqrt(to[u][k]);
   }
  }
 }
 double charge(int u,int v)const{
  if(!factor)return 0.;
  double overlap=0;
  for(int k=0;k<16;k++)overlap+=from[u][k]*to[v][k];
  return -factor*log(clamp(overlap,.00001,1.));
 }''')
    return s
if __name__=='__main__':(root/'bin/v43_study/transport.cpp').write_text(transform())

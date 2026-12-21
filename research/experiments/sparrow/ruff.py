from stoop import *
def ruff0(z,hold='.1',current='2.15',incoming='.12',period='2.',temp='.065'):
 mark='static int invK,invQ[505][12],nr[505];'
 assert z.count(mark)==1
 z=z.replace(mark,'')
 z=z.replace('static inline double deltaF(',mark+'\n'+(d/'ruff.inc').read_text().replace('t=.065;','t='+temp+';')+'\nstatic inline double deltaF(')
 src='  int k=count++;\n  while(k&&key[k-1]<value){'
 z=z.replace(src,'  if(bands.active)value='+hold+'*value+bands.at(u,v)-'+current+'*(i+1==j);\n'+src)
 z=z.replace('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','''double x=weight[u][v]-alpha*res[u];
   if(bands.active)x+=bands.unit*'''+incoming+'''*clamp(bands.at(u,v),-8.,0.);
   int t=min(11,n);''')
 z=z.replace(' const double curve=0.11,',''' double nextBand=.218;
 const double curve=0.11,''')
 z=z.replace('   if(soft&&frac>=adjustAt){','''   if(soft&&frac<.91&&(frac>=nextBand||(bands.active&&bands.rev!=mirrored))){
    nextBand=frac+'''+period+''';
    bands.compute(s);
    for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
    prepareIncoming();
   }
   if(soft&&frac>=adjustAt){''')
 assert z.count('bands.at(')==2 and z.count('bands.compute')==1
 return z
def ruff():return ruff0(ibis())
if __name__=='__main__':
 for name in sys.argv[1:]:squeeze(name,globals()[name](),545,67590)

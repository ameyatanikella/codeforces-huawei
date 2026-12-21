from stoop import *
from build import probe
def audit():
 code='\n'.join((d/(a+'.inc')).read_text()for a in ['fringe','prism','prism_audit'])
 return probe(ibis(),code,'triples(cur);')
if __name__=='__main__':(b/'prismProbe.cpp').write_text(audit())

def live(z):
 code=(d/'fringe_live.inc').read_text().replace('fringe','prism').replace('Fringe','Prism')
 code=code.replace('  if(v==s.p)return false;', '''  if(v==s.p||samples<3)return false;
  int other=(samples-1-(h%(d-1))-1)%size;
  vector<int> v2(N);
  if(!(mode&1073741824)&&!(mode&8192)&&!BEST.p.empty())v2=BEST.p;
  else if((mode&268435456)&&net.n)copy_n(net.p[chooser.range(net.n)],N,v2.begin());
  else{
   int lag=chooser.range(d-1)+1;
   if(lag!=h)other=(samples-1-lag)%size;
   for(int k=0;k<N;k++)v2[k]=path[other][mirrored?N-1-k:k];
  }
  if(v2==s.p||v2==v)
   for(int k=0;k<N;k++)v2[k]=path[other][mirrored?N-1-k:k];
  if((mode&536870912)&&(v2==s.p||v2==v))return false;''')
 code=code.replace('prism.solve(s.p,v,slope,rate,backwards,ans,hard?0.:pressure*4.);','''int cap=mode&67108864?6600:mode&134217728?79000:24000;
  prism.solve(s.p,v,v2,slope,rate,backwards,ans,hard?0.:pressure*4.,cap);''')
 code=code.replace('  hybrids+=int(ans!=v);','  hybrids+=int(ans!=v&&ans!=v2);').replace('if(ans==v&&!(mode&2097152))','if((ans==v||ans==v2)&&!(mode&2097152))')
 code=code.replace('  fprintf(stderr,"prism ', '  fprintf(stderr,"prismSearch %d %d %lld\\n",prism.calls,prism.hit,prism.states);\n  fprintf(stderr,"prism ')
 z=z.replace('static void anneal(', (d/'prism.inc').read_text()+'\n'+code+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11,',' prismLive.init(deadline);\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&prismLive.tryit(s,win,frac,iters,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 z=z.replace('purse.reset();closeWindows();','prismLive.show(iters,accepted);purse.reset();closeWindows();')
 assert all(k in z for k in ['prismLive.init','prismLive.tryit','prismLive.show','int cap=mode&','prismSearch'])
 return z
if __name__=='__main__':(b/'prism.cpp').write_text(live(ibis()))

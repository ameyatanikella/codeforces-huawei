"""Use the evolving mobility of individual neighbors, rather than a
single target for newly accepted changes. Fit no coefficients here."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 body=(d/'thermal.inc').read_text().replace('CONF','int mode=0;'if live else 'static constexpr int mode='+str(m)+';')
 var={'DIAG':'ll checks=0,n=0;double sum=0,ss=0;',
 'VERIFY':'''if(mode&32768){
   for(int k=0;k<=N;k++){
    int i=k?s.p[mirrored?N-k:k-1]:N, j=k<N?s.p[mirrored?N-1-k:k]:N;
    if(last[i]!=j||where[i]!=k||age[i]<0||abs(heat[i])>.477||changed[i]<0||changed[i]>1.00001)abort();
    checks++;
   }
  }''',
 'RECORD':'++n;sum+=x;ss+=x*x;if(!(x>.51&&x<2.))abort();'}
 for q,t in var.items():body=body.replace(q,t if live else '')
 sub('struct Filter{',body+'\nstruct Filter{')
 sub('   if(adapt&&iters&&(iters&8191)==0){','   if(soft&&!(iters&8191))thermal.update(s,frac);\n   if(adapt&&iters&&(iters&8191)==0){')
 # The same coin is used for the entire repair, with no redraw.
 sub('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;',
 '''   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;
   double field=thermal.factor(s,m);
   if(!(thermal.mode&128))coin*=field;''')
 sub('  bool accept=key>=boundary;', '  if(thermal.mode&128)key+=thermal.factor(s,m)-1.;\n  bool accept=key>=boundary;')
 if live:
  sub(' propagateWindows();',' propagateWindows();thermal.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &th=thermal;
 fprintf(stderr,"thermal %ld %ld %lld %lld %.7f %.7f\\n",iters,accepted,th.checks,th.n,th.sum,th.ss);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 save('thermal',safe(make(dunlin())))

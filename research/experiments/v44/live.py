"""Insert the common-subsequence DP during the search, using only one walk."""
from profile import base,b
from branch import counts
from pathlib import Path
d=Path('research/experiments/v44')
def edit(s,conf=None,checks=False):
 def kv(k,v):return str(conf.get(k,v)) if conf else 'atof(envs("O_'+k.upper()+'","'+str(v)+'"))'
 z=(d/'overlay.inc').read_text()
 if not checks:z=z[:z.index('  // audit')]+'''  ll c=fullCost(ans);int charge=0;
  if(pen)for(int i=0;i<N;i++){
   int v=ans[i];charge+=pen->multiplier[v]*WindowPenalty::distance(v,i);
  }
 '''+z[z.index('  // end audit'):]
 z=z.replace('int cap=Width,','int cap=Width,').replace('++jobs;if(!split','if(!split' if conf else '++jobs;if(!split')
 if conf:z=z.replace('++wide;','').replace('++solved;','').replace('nlabels+=k;','').replace('++pass;','').replace('++win;','')
 z=z.replace('  if(!charge)offerBest(b);','  if(!charge&&validOrder(ans))offerBest(b);')
 z=z.replace('  if(k||mask)abort();','  if(k||mask)return false;')
 z=z.replace('  if(c>B)return false;', '''  if(c>B)return false;
  for(int i=0;i<N;i++)x[ans[i]]=i;
  for(int i=0;i<N;i++)for(int v:succ[i])if(x[i]>=x[v])return false;''')
 if not conf:z=z.replace('  if(s.p==ans)return false;','  if(s.p==ans)return false;++x44;')
 s=s.replace('static void anneal(',z+'\nstatic void anneal(')
 s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 static Overlay combine;
 static RNG orng(84531829);
 const int every44='''+kv('rate',8192)+''',age44='''+kv('age',450)+''';
 const double beg44='''+kv('beg',.33)+''',stop44='''+kv('end',.953)+''',hard44='''+kv('hard',1)+''';''')
 s=s.replace('   if(mainPass&&shortlist&&frac>=nextMerge', '''   if(soft&&!(iters&(every44-1))&&frac>=beg44&&frac<stop44&&net.n>1){
    int age=min(age44,net.n-1);
    int t=net.n-2-orng.range(age);
    if(combine.solve(s,net.p[t],7,&win,pressure*hard44,price))++accepted;
   }
   if(mainPass&&shortlist&&frac>=nextMerge''')
 if not conf:s=s.replace(' fprintf(stderr,"stats ',''' fprintf(stderr,"overlay %lld %lld %lld %lld %lld %lld\\n",combine.jobs,combine.wide,combine.solved,combine.nlabels,combine.pass,combine.win);
 fprintf(stderr,"stats ''')
 return s
if __name__=='__main__':
 (b/'live.cpp').write_text(edit(counts(base())))

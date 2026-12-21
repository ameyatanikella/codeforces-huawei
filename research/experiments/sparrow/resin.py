"""Learn recovery effort per opportunity using decayed yield estimates.
Control bits 16 and 32 invert the policy and match the exploration pool.
256 and 512 fix low and high, and 8192 runs regular Dunlin."""
from loon import *
def adapt(z,setting=None):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x));z=z.replace(x,y)
 src=(d/'resin.inc').read_text()
 if setting is not None:
  src=src[:src.index(' int mode=')]+f' static constexpr int mode={setting};\n'+src[src.index(' struct Sample'):]
  src=src[:src.index('  updated++;')]+src[src.index('\n }\n} resin;'):]
  src=src.replace('  count[k]++;','')
  assert 'abort()'not in src and 'epoch%256' in src
 else:
  sub(' const double curve=0.11,',' resin.setup();\n const double curve=0.11,')
  sub('purse.reset();closeWindows();','resin.show(iters,accepted);purse.reset();closeWindows();')
 sub('static bool retried;',src+'\nstatic bool retried;')
 sub(' if(depth==prevDepth)retried=false;', ''' resin.visit(m.c-m.a);
 if(depth==prevDepth)retried=false;''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     double lr=limitR,er=recovery,wr=weightR;
     resin.work=0;
     int run=prevDepth&&!(resin.mode&8192)?resin.select(d+coin-bump,1./invT,limitR,er,weightR,prevDepth):-1;
     extension=er/invT;
     double fv=0;
     if(resin.mode&3072)fv=s.F()-win.total*pressure;
     bool ok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);
     if(run>=0){
      if(ok&&(resin.mode&3072))fv=s.F()-win.total*pressure-fv;
      else fv=0;
      resin.finish(run,ok,fv,1./invT);
     }
     limitR=lr;weightR=wr;
     if(ok){''')
 if setting is None:
  sub('     bool ok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);',"""     bool audit=(resin.mode&4096)&&!(resin.updated%512);
     vector<int> original;
     if(audit)original=s.p;
     bool ok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);
     if(audit){
      ll gi,ei;fullGEi(s.p,gi,ei);int gap=0;
      if(!ok&&s.p!=original)abort();
      for(int k=0;k<N;k++){
       int u=s.p[k];if(s.pos[u]!=k)abort();
       gap+=win.multiplier[u]*win.distance(u,k);
       for(int q:succ[u])if(s.pos[q]<=k)abort();
       if(s.PO[k+1]!=s.PO[k]+O[u]||s.PP[k+1]!=s.PP[k]+PIN[u])abort();
      }
      if(gap!=win.total||gi!=s.Gi||ei!=s.Ei||fullCost(s.p)!=s.cost)abort();
     }""")
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=adapt(dunlin());(b/'resin.cpp').write_text(z);print('resin',len(z))

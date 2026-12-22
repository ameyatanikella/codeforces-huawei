from workshop import *
import rewind
def make(z,m=None):
 live=m is None
 z=rewind.make(z,m)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('struct Change{int n;double improvement;', 'struct Change{int n,charge;ll dc;double improvement;')
 sub(' double quality;',' double quality;int debt=0;ll bill=0;')
 a=z.index('struct Rewind{')
 end=z.index('} rewind0;',a)
 s=z[a:end]
 s=s.replace('void save(const State&s){','void save(const State&s,const WindowPenalty&w){')
 s=s.replace('  c.improvement=', '  c.charge=w.total-debt;debt=w.total;c.dc=s.cost-bill;bill=s.cost;\n  c.improvement=')
 s=s.replace('w.total=pay;save(s);','w.total=pay;save(s,w);')
 s=s.replace('  int succ0[505],','  int succ0[505],')
 core=(d/'reprise.inc').read_text()
 state=s.index('  if(total<=5')
 q=s.index('   h.p.resize',state)
 if live:
  core=core.replace('GRAPH','int dep[12]={};double val[12];').replace('WEIGHT','if(mode&4096)val[i]=gain;')
  core=core.replace('EDGE','if(mode&4096)dep[i]|=1<<p;')
  core=core.replace('UNDO','if((mode&4096)&&temp[a.u]!=a.x)abort();')
  core=core.replace('VERIFY','''if(mode&4096){
   int f[505]={};
   for(int i=0;i<=N;i++)if(temp[i]<0||temp[i]>N||f[temp[i]]++)abort();
   double best=0,adopted=0;
   int chosen=0;
   for(int i=0;i<age;i++)if(flow0.lvl[i]>=0)adopted+=val[i],chosen|=1<<i;
   for(int i=0;i<age;i++)if((chosen>>i&1)&&(dep[i]&~chosen))abort();
   for(int g=1;g<(1<<age);g++){
    double cur=0;
    for(int i=0;i<age;i++)if(g>>i&1){
     if(dep[i]&~g){cur=-1e15;break;}
     cur+=val[i];
    }
    best=max(cur,best);
   }
   if(abs(best-adopted)>2e-10)abort();
   ++checks;
  }
  ++tried;''')
 else:
  for k in 'GRAPH WEIGHT EDGE UNDO VERIFY'.split():core=core.replace(k,'')
 t=s[q:]
 assert t.count('continue;')==5,t
 t=t.replace('continue;','return false;')
 t=t.replace('   return true;\n  }\n  return false;', '   return true;')
 t=t.replace('   if(gain+(mode&512?', '   if((mode&128)||gain+(mode&512?')
 s=s[:state]+core+t
 s=s.replace('int succ0[505],mark[505]{},stamp=0,total=0;', 'int succ0[505],total=0;')
 z=z[:a]+s+z[end:]
 sub('rewind0.save(s);','rewind0.save(s,win);')
 return z
if __name__=='__main__':
 save('reprise',safe(make(dunlin())))
 z=make(dunlin(),1)
 assert z.count('{')==z.count('}')and 'abort();'not in z

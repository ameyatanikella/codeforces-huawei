"""Choose old partners from a rolling window of actual changes.
Each candidate is identified by its agent, in original route orientation.
Fulmar favors changes coinciding with unusually good progress.
Razorbill favors the partners that have often been recovered from scratch."""
from wake import *
def fixed_wake(z,reward=True,limit=6,share=9,period=2048):
 z=wake(z)
 a=z.index(' struct Choice{int v,seen,born;')
 e=z.index('} wake;',a)
 src=''' struct Choice{int v,visits;double sum;};
 struct Row{
  Choice list[12];int n=0,last=-1;
  void note(int v,double value){
   if(v<0)return;
   int j=0;while(j<n&&list[j].v!=v)j++;
   Choice item={v,0,0.};
   if(j<n)item=list[j];else if(n<12)n++;
   for(int k=min(j,11);k>0;--k)list[k]=list[k-1];
   ++item.visits;item.sum+=value;list[0]=item;
  }
  void update(int v,double y){
   if(last!=v){note(last,-y);note(v,y);last=v;}
  }
 } rows[2][505];
 int tick=0;
 double ema=0,avg=0,previous=0;
 ll bill=0;int pen=0;
 void observe(const State&s,long it,int total,double price,double pressure,double){
  if(it&'''+str(period-1)+''')return;
  double now=s.F();
  double d=tick?now-previous-(price-1)*(s.cost-bill)*INV_B-pressure*(total-pen):0.;
  double r=tick>4?clamp((d-ema)/max(1.e-9,avg),-2.,2.):0.;
  previous=now;bill=s.cost;pen=total;
  avg+=.083*(abs(d-ema)-avg);ema+=.083*(d-ema);tick++;
  for(int i=0;i<N;++i){
   int u=s.p[i];
   rows[mirrored][u].update(s.at(i+1),r);
   rows[!mirrored][u].update(s.at(i-1),r);
  }
 }
 int pick(int u,int live,uint64_t bits,bool){
  if(tick<5||int(bits>>5&15)>='''+str(share)+''')return -1;
  auto&r=rows[mirrored][u];int n=min('''+str(limit)+''',r.n);
  if(!n)return -1;
  int st=r.list[0].v==live;
  if(st==n)return -1;
  auto take=[&](int shift){
   int j=st+int(((bits>>shift&255)*(n-st))>>8);
   return r.list[j].v==live?0:j;
  };
  auto merit=[](const Choice&q){return q.sum/(q.visits+1.4);};
  int a=take(10),b=take(24);
  return r.list[merit(r.list[b])>merit(r.list[a])?b:a].v;
 }
'''
 if not reward:
  src=src.replace('int v,visits;double sum;', 'int v,visits;').replace('{v,0,0.}', '{v,0}').replace('item.sum+=value;', '').replace('q.sum/(q.visits+1.4)','q.visits')
  src=src[:src.index(' double ema=')]+src[src.index(' void observe'):src.index('  double now=')]+'  tick++;double r=0.;\n'+src[src.index('  for(int i=0;i<N;'):]
 z=z[:a]+src+z[e:]
 for v in [' wake.init();\n','wake.u0=-1;','wake.report(iters,accepted);','wake.record(s);']:
  assert v in z,v
  z=z.replace(v,'')
 return z
def fulmar():return fixed_wake(dunlin())
def razorbill():return fixed_wake(dunlin(),False)
def coot():
 # Direct control to test the paired early intervention on the present core.
 z=dunlin()
 assert z.count('initprice=.35,')==1
 return z.replace('initprice=.35,','initprice=.68,')
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(('preview_' if 'preview'in os.environ else '')+name,z,565,67400)

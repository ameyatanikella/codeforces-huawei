from kagu import *
from moraine import mark
def tune(z,model):
 z=mark(z)
 def cut(a,b,r=''):
  nonlocal z
  i=z.index(a);z=z[:i]+r+z[z.index(b,i):]
 cut(' int mode=0,n=0,checked=0,jobs=0;',' double price(double old,int legal',f''' static constexpr int mode={model};
 int n=0,jobs=0;
 double load=0,level=0,prob=0,last=0,initial=0;
 void init(){{
  for(int i=0;i<N;i++)jobs+=lo[i]>0||hi[i]<N-1;
 }}
 void sample(const WindowPenalty&w){{
  if(jobs){{n++;load+=log1p(.25*w.total);}}
 }}
''')
 cut(' void show(long it,long ac){\n  fprintf(stderr,"moraine','} moraine;')
 z=z.replace('moraine.show(iters,accepted);','').replace('moraine.sample(s,win,frac,control,pressure,invT);','moraine.sample(win);')
 return z
def babbler():return tune(kagu(),0)
def bushchat():return tune(kagu(),8192)
def motmot():return tune(kagu(),67108864+8388608+16777216)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]();assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)

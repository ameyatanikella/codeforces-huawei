from workshop import *
import re,json,hashlib
import yoke,pentad,thermal,terrace,timetable,twill
from cordage_design import settings
policies=[yoke,pentad,thermal,terrace,timetable]
axes=[v.__name__ for v in policies]+twill.axes
assert len(axes)==16
def make(z,modes,bits=None):
 live=bits is None
 if not live:assert not set(bits)-set(axes)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 if live:
  sub('static int N;', '''struct Cordage{
 unsigned mask;
 bool pick(int k)const{return mask>>k&1;}
} cord;
static int N;''')
 z=twill.make(z,bits)
 for job in [pentad,yoke,thermal,terrace,timetable]:
  name=job.__name__;k=axes.index(name)
  if not live and name not in bits:continue
  m=modes[name];assert m>0
  z=job.make(z,m)
  if live:
   # Only enable the chosen arm. Diagnostic counters are absent and
   # the complete control uses precisely the same executable.
   a='static constexpr int mode='+str(m)+';'
   sub(a,'int mode=0;')
 if live:
  sub(' propagateWindows();',''' propagateWindows();
 cord.mask=unsigned(atoi(envs("CORD_BITS","0")));
 '''+'\n '.join(name+'.mode=cord.pick('+str(k)+')?'+str(modes[name])+':0;'for k,name in enumerate(axes[:5])))
  sub('purse.reset();closeWindows();',''' fprintf(stderr,"cordage %u %ld %ld\\n",cord.mask,iters,accepted);purse.reset();closeWindows();''')
 assert z.count('{')==z.count('}')
 return z
def verify():
 m=dict(yoke=3,pentad=3,thermal=6,terrace=257,timetable=90)
 base=dunlin();assert make(base,m,[])==base
 v=make(base,m);assert all('cord.pick('+str(i)+')'in v for i in range(16))
 assert 'cord.'not in make(base,m,axes)
 for i in axes:
  s=make(base,m,[i])
  assert s!=base and 'cord.'not in s
 print('All 16 interventions and the unchanged program reconstruct.')
if __name__=='__main__':
 verify()
 if 'build'in sys.argv:
  z=json.load(open(d/'cordage_choices.json'))
  save('cordage',safe(make(dunlin(),z)))

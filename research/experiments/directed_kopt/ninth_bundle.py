from eighth_bundle import *
sys.path.insert(0,str(k))
import circuit,prefixpair,forkwalk
def base65(parent=None):
 z=circuit.build(8,parent)
 i=z.index('struct Circuit{')
 a,z=z[:i],z[i:]
 edits=[(' static constexpr int plan=8;', ' '),('BADN&&!(plan&32)','BADN'),('plan&1?8:plan&2?55:20','20'),('if(plan&8){','{'),('plan&16?256:plan&64?4096:1024','1024'),('(plan&128?.95:plan&256?2.85:1.78)','1.78'),('if(!(plan&512))room','room'),('(plan&1024?.6:.28)','.28'),('if(!(plan&2048)||!moved){s=keep;w=tab;}else chosen=moved;','s=keep;w=tab;'),('soft&&circuit.plan&&frac>(circuit.plan&4096?.58:.12)&&frac<.958&&!(iters&(circuit.plan&8192?4095:circuit.plan&16384?32767:16383))','soft&&frac>.12&&frac<.958&&!(iters&16383)')]
 z=cut(z,'  if(plan&4){','  for(int t=0;n<span&&t<n;t++)')
 for x,y in edits:
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 assert 'plan&' not in z[:z.index('static void anneal(')]
 return a+z
def p72():
 return trim_numbers(shorten(base65(precise.narrow())))
def choices():
 z=base65()
 return {72:p72(),73:forkwalk.build(1024,z),74:prefixpair.build(4,z)}
def packgroup(choices,tag):
 group={}
 for i,z in choices.items():
  n='pathlk'+str(i);name=tag+n
  dest=root/'bin/sparrow'/(name+'_min.cpp')
  if not dest.exists():checksize(name,z)
  if not dest.exists():
   print('size failed',n);continue
  data=dest.read_bytes();size=len(data)+data.count(b'\n')
  print('measured',n,len(z),size)
  if size<=65536:group[n]=z
 if group:check(group);print(commit(group))
if __name__=='__main__':
 assert '380 valid' in (j/'forkwalk.log').read_text()
 x=choices()
 if not ('verified pairs' in (j/'prefixexhaust.log').read_text() and 'checked' in (j/'validate_pair.log').read_text()):del x[74]
 packgroup(x,'pre9')

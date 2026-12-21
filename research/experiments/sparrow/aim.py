from siskin import *
from harrier import harrier

def clean_h():
 z=seal(harrier())
 return z.replace("if(cell.key==index&&tide.at-cell.when", "if(cell.when&&cell.key==index&&tide.at-cell.when")
def direct(z,mode=None):
 # Factorial comparisons at constant core. 0--255 are the consistently
 # signed early history, bill, depth, and repair axes. 256 and 512 test
 # an adaptive strategy alongside them. For release, specialize the code.
 dyn=mode is None
 def choose(k,orig,alt):
  if dyn:return f'((aimMode&{k})?({alt}):({orig}))'
  return alt if mode&k else orig
 def sub(k,l,o,new):
  nonlocal z
  assert z.count(l+o+';')==1,(l,o)
  z=z.replace(l+o+';',l+choose(k,o,new)+';')
 if dyn:
  z=z.replace(' const double curve=0.11,', ' int aimMode=atoi(envs("MODE","0"));\n const double curve=0.11,')
  z=z.replace(' purse.reset();closeWindows();',' fprintf(stderr,"aim %ld %ld %.6f %.5f\\n",iters,accepted,extra,s.cost*INV_B);purse.reset();closeWindows();')
  z=z.replace('\npurse.reset();closeWindows();','\nfprintf(stderr,"aim %ld %ld %.6f %.5f\\n",iters,accepted,extra,s.cost*INV_B);purse.reset();closeWindows();')
 sub(1,'oldP=','4','2')
 assert 'initprice=0.71,' in z
 z=z.replace('initprice=0.71,','initprice='+choose(2,'0.71','.35')+',')
 sub(4,'origin=','.12','.039')
 sub(8,'recovery=','2.18','1.63')
 sub(16,'limitR=','.5','.34')
 sub(32,'weightR=','.9','.82')
 sub(64,'timeoutR=','17','8')
 if 'layers=frac<.45?5:13;' in z:sub(128,'layers=','frac<.45?5:13','frac<.45?7:13')
 else:z=z.replace('   if(soft&&frac>=reflect','   layers='+choose(128,'12','frac<.45?7:13')+';\n   if(soft&&frac>=reflect')
 if dyn or mode&512:
  # Cost improving moves already receive a true reward. Keep extra
  # pressure when remaining room is small, fade it in the interior.
  orig='if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);'
  expr='clamp((s.cost*INV_B-.76)*3.7,0.,1.)'
  z=z.replace(orig,orig.replace('initprice',choose(512,'initprice',expr)))
 if dyn or mode&256:
  # Spend early changes on novel adjacencies and later ones on the archive.
  alt='frac<.25?1:frac<.73?2:3'
  z=z.replace('   if(soft&&frac>=reflect','   oldP='+choose(256,choose(1,'4','2'),alt)+';\n   if(soft&&frac>=reflect')
 assert not dyn or 'aim %ld' in z
 return z
if __name__=='__main__':
 for name,f in [('aim',linnet),('aimH',clean_h)]:
  a=direct(f())
  (b/(name+'.cpp')).write_text(a)
  print(name,len(a),a.count("aimMode"))

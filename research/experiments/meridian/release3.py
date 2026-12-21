from publish import *
sys.path.insert(0,str(D.resolve()))
from closure import closure
from learn import learn
from weave import weave
from softcap import soft
from prepare_north import lean
from north import source,corrected
def rank(z,m):
 z=learn(z,m)
 z=section(z,'struct Ranker{','struct Memo{','')
 z=replace(z,' rank0.init('+str(m)+');','')
 def yes(b):return bool(m&b)
 if yes(256):
  z=section(z,'    if(rank0.blend){','    gain+=min(ceiling,earned);','')
 else:
  z=replace(z,'if(rank0.blend){','{')
  z=replace(z,'     int t=rank0.mode;', '')
  z=replace(z,'     if(t&64)pred=.27*opt-.064*med+.17*min({wa,wb,wc});\n     else{','     {')
  if yes(2):z=replace(z,'      if(t&2){','      {');z=section(z,'      }else{\n       double middle=','     earned+=rank0.','      }\n     }\n')
  else:
   z=section(z,'      if(t&2){','       double middle=', '      {\n')
   if yes(1):
    z=section(z,'+.039*bonus:', ';\n      }', '+.039*bonus')
    z=replace(z,'pred=t&1?', 'pred=')
   else:z=section(z,'pred=t&1?', '.118*opt','pred=')
  z=replace(z,'rank0.blend', '.48' if yes(4)else '1.')
  z=replace(z,'rank0.origin', '0.' if yes(8) else '.155'if yes(16) else '.078')
 z=replace(z,'(rank0.mode&32?caution:.18)', 'caution'if yes(32) else '.18')
 if m&(128+512):
  z=replace(z,'if(rank0.first){', '{')
  z=replace(z,'rank0.first', '.33' if yes(128)else'.72')
 else:z=section(z,'  if(rank0.first){','  bool accept=key>=boundary;', '')
 assert 'rank0'not in z
 return z
policies={'mr36':(0,128),'mr37':(1,128),'mr38':(0,8),'mr39':(1,1),'mr40':(0,None,0),'mr41':(1,None,1),'mr42':(0,128,256),'mr43':(1,None,256),'mr44':(1,None,1,1),'mr45':(0,None,256,1),'mr46':(1,128,256),'mr47':(0,None,264),'mr48':(0,0),'mr49':(1,0)}
def build(n,ranking,cut=None,w=False):
 z=corrected(source(),1)if n else kagu()
 if ranking!=None:z=rank(z,ranking)
 if cut!=None:
  if w:z=weave(z,cut)
  elif cut&256:z=soft(z,cut)
  else:z=closure(z,cut)
 if n:z=lean(z)
 return trim(z)
def program(name):return build(*policies[name])
if __name__=='__main__':
 from cpu import cpumany,published
 for name in sys.argv[1:]:
  z=program(name)
  if os.getenv('DRY'):print(name,len(z))
  elif os.getenv('TRY'):compact(name,z,False)
  else:
   compact(name,z)
   if os.getenv('CPU'):cpumany(published([name]))

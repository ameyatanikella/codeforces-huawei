from common import *
from balanced_clock import test
import rematch
import carrelease
def extra():
 assert 'full checks 339' in (j/'preround.log').read_text()
 assert 'full checks 1041589' in (j/'carrier.log').read_text()
 assert (g/'lkrematch').exists()
 modes=[0,1,2,16,32,128,512,8193,8208,9217]
 new=carrelease.issue()
 if not (j/'duplexproof.log').exists():
  with (j/'duplexproof.log').open('x')as out:
   result=sp.run([sys.executable,'-u','-c',f'import sys;sys.path.insert(0,{str(k)!r});import duplex;duplex.proof()'],stdout=out,stderr=sp.STDOUT)
   print('dual validation',result.returncode,flush=True)

 if '182 valid' in (j/'duplexproof.log').read_text() and not (j/'pairgrow_release.log').exists():
  with (j/'pairgrow_release.log').open('x')as out:
   result=sp.run([sys.executable,'-u','-c',f'import sys;sys.path.insert(0,{str(k)!r});from pairgrow import issue;print(issue())'],stdout=out,stderr=sp.STDOUT)
   print('pair release',result.returncode,flush=True)
  if result.returncode==0:new+=['pathlk42','pathlk43','pathlk44']
 return new+[rematch.n+':'+str(i)for i in modes]

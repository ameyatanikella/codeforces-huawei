"""Diagnostic only. How often would the failure table immediately reject
the favorite or the second choice? No coefficients are fitted here."""
from pathlib import Path
import struct,sys,collections
b=Path('bin/sparrow')
def report(tag):
 x=collections.Counter()
 for path in sorted((b/tag).glob('*rowan*.log')):
  q=path.with_suffix('.samples').read_bytes()
  if not path.read_text().startswith('rowan ')and '\nrowan 'not in path.read_text():continue
  assert len(q)%196==0
  x['files']+=1
  for at in range(0,len(q),196):
   g,p,won,depth=struct.unpack_from('=4f',q,at)
   hit=struct.unpack_from('=f',q,at+24*4)[0]
   group=['other','backup','first'][int(p)]
   if hit:assert depth==1 and not won
   x[group]+=1;x[group+'hit']+=int(hit)
 print(tag,x['files'],'completed')
 for k in ['first','backup','other']:print(k,x[k+'hit'],x[k],round(100*x[k+'hit']/max(x[k],1),3),'%')
if __name__=='__main__':
 for tag in sys.argv[1:]:report(tag)

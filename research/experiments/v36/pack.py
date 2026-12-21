"""Build the compact source. The input is the readable source, including platform branches."""
import collections,itertools,sys,re
from pathlib import Path
# Loading this function must not change which pack.py is seen by spawned workers.
from importlib.util import module_from_spec,spec_from_file_location
_shrink_spec=spec_from_file_location('v27_shrink',Path(__file__).resolve().parent.parent/'v27/shrink.py')
_shrink=module_from_spec(_shrink_spec)
_shrink_spec.loader.exec_module(_shrink)
compact=_shrink.compact
def pack(s):
 src=compact(s)
 n=src.index('struct RNG')
 head,body=src[:n],src[n:]
 before=body
 words=re.compile(r'''"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'|\b[A-Za-z_]\w*\b''')
 counts=collections.Counter(w for w in words.findall(body) if w.isidentifier())
 aliases={}
 chars='ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789'
 names=iter(x for a in 'ZYXVUW' for b in chars if (x:=a+b) not in counts)
 total=len(src.encode())+src.count('\n')
 for name in sorted(counts,key=lambda k:(len(k)-2)*counts[k]-len(k),reverse=True):
  saving=(len(name)-2)*counts[name]-len(name)-13
  if saving<=0 or total<65100:break
  if name.startswith('_'):continue
  short=next(names)
  aliases[name]=short
  head+=f'#define {short} {name}\n'
  total-=saving
 body=words.sub(lambda m:aliases.get(m[0],m[0]),body)
 restore={b:a for a,b in aliases.items()}
 assert words.sub(lambda m:restore.get(m[0],m[0]),body)==before
 c=head+body
 size=len(c.encode())+c.count('\n')
 print('LF, lines, CRLF, aliases',len(c.encode()),c.count('\n'),size,len(aliases))
 assert size<=65536
 return c
if __name__=='__main__':
 c=pack(Path(sys.argv[1]).read_text())
 Path(sys.argv[2]).write_text(c)

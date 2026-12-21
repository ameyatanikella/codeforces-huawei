from pathlib import Path
import re,sys,collections
def compact(s):
 lines=[]
 # Only standalone // comments are present in the added kernels.
 for l in s.splitlines():
  top=l=='}'
  l=l.split('//',1)[0].strip()
  if not l:continue
  if l.startswith('#'):lines.append(l);lines.append('');continue
  if not lines:lines.append('')
  # Preserve word boundaries and compound tokens.
  tags=re.findall(r'''"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'|[a-zA-Z_0-9.]+|[^\s]''',l)
  for tag in tags:
   if lines[-1] and ((lines[-1][-1].isalnum() or lines[-1][-1] in '_."') and (tag[0].isalnum() or tag[0] in '_."') or (lines[-1][-1]+tag[0] in ['++','--','//','/*'] and lines[-1][-1] not in '+-')):lines[-1]+=' '
   lines[-1]+=tag
  if top:lines.append('')
 return '\n'.join(x for x in lines if x)+'\n'
if __name__=='__main__':
 s=Path(sys.argv[1]).read_text()
 c=compact(s)
 print(len(c),c.count('\n'),len(c)+c.count('\n'))
 Path(sys.argv[2]).write_text(c)

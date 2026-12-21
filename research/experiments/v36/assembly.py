import os,re,sys,hashlib
from pathlib import Path
D=Path(os.environ['D'])
for mode in ('','.mock'):
 results=[]
 for a in sys.argv[1:]:
  src=(D/(a+mode+'.s')).read_text()
  # Clang embeds the source basename in the static initializer symbol.
  src=src.replace('_GLOBAL__sub_I_'+a+'.cpp','_GLOBAL__sub_I_source.cpp')
  src=re.sub(r"^(_+GLOBAL__sub_I_source[.]cpp:)[ \t]+",r"\1 ",src,flags=re.M)
  norm=re.sub(r'^\s*\.file\s+.*$', '',src,flags=re.M).encode()
  print(a,mode or 'native',len(norm),hashlib.sha256(norm).hexdigest())
  results.append(norm)
 assert all(q==results[0]for q in results),'Investigate machine-code differences'

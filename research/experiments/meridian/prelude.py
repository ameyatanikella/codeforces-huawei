from pathlib import Path
import re,sys
sys.path.insert(0,'research/experiments/v36')
from packseq import tokens
for name in sys.argv[1:]:
 a=Path('bin/meridian',name+'.cpp').read_text()
 b=Path('versions/compact',name+'.cpp').read_text()
 def part(z):
  z=re.split(r'^#define (?!HX\b|LX\b|CW\b)|^struct RNG',z,maxsplit=1,flags=re.M)[0]
  z=re.sub(r'//[^\n]*|/\*.*?\*/','',z,flags=re.S)
  return [v for v in z.splitlines() if v.startswith('#')],tokens(z)
 c,d=part(a),part(b)
 assert c[0]==d[0]
 if c[1]!=d[1]:
  i=next(i for i in range(len(c[1]))if i>=len(d[1])or c[1][i]!=d[1][i])
  print('mismatch',i,c[1][i-5:i+5],d[1][i-5:i+5])
 assert c==d
 print(name,len(d[0]),'directives,',len(d[1]),'tokens including Windows and x86 branches matched')

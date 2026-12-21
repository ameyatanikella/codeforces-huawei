from pathlib import Path
import re,sys
p=Path('/tmp/ic21/papers')
for i in sys.argv[1:] or range(12):
 file=p/f'{i}.txt'
 if not file.exists(): continue
 s=file.read_text()
 print(i,len(s),s[:150].replace('\n',' '))
 print(' | '.join(k.strip() for k in s.splitlines() if re.match('^([IVX]+\\.|[0-9]+(\\.[0-9]+)*[. ]|Algorithm [0-9]+|ABSTRACT|Conclusion)',k.strip()) and 5<len(k.strip())<70 and not k.strip()[0].islower())[:420])

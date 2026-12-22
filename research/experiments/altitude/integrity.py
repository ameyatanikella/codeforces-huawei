from pathlib import Path
from hashlib import sha256
d=Path(__file__).parent
for tag in ['altitude','updraft','glide']:
 size=Path('versions/compact/'+tag+'.cpp').read_bytes()
 assert len(size)+size.count(b'\n')<=65536
 assert len(list(d.glob('gcc-'+tag+'-*.log')))==4
 assert all('passed' in a.read_text()for a in d.glob('gcc-'+tag+'-*.log'))
 assert len(list(d.glob(tag+'-*.rss')))==2
 assert all('valid: yes' in a.read_text()for a in d.glob(tag+'-*.score'))
 assert (d/(tag+'.san')).read_text().count('valid: yes')==12
 assert (d/(tag+'.valid')).read_text().strip()=='123 valid of 123'
 rss=[a.read_text().strip().splitlines()for a in d.glob(tag+'-*.rss')]
 print(tag,len(size)+size.count(b'\n'),'CRLF bytes, max wall',max(float(x[0].split()[0])for x in rss),'seconds, max RSS',round(max(int(x[1].split()[0]) for x in rss)/1048576,2),'MiB, 4 GCC builds, 12 sanitizer tests and 123 short checks passed')

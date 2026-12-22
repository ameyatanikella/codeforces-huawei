from pathlib import Path
import csv,re,hashlib,difflib
out=Path(__file__).parent
names=[Path('versions/compact/summit.cpp'),Path('versions/compact/eddy.cpp'),Path('versions/compact/tempo.cpp')]
files=sorted((p for p in Path('..').glob('*.cpp')if re.search('Trellis|ROUTE_TL|Qsum',p.read_text(errors='replace'))),key=lambda p:p.stat().st_mtime)
def tokens(s):
 d=dict(re.findall(r'^#define (\w+) (.*)$',s,re.M))
 t=re.sub(r'^#.*$|//[^\n]*|/\*(?:.|\n)*?\*/','',s,flags=re.M)
 for _ in range(10):
  y=re.sub(r'\b\w+\b',lambda m:d.get(m[0],m[0]),t)
  if y==t:break
  t=y
 return re.findall(r'"(?:[^"\\]|\\.)*"|\w+|[^\s]',t)
def inventory():
 from extract import align
 paths=names+files
 allfiles={};known={}
 for p in Path('versions/compact').glob('*.cpp'):known[hashlib.sha256(p.read_bytes()).hexdigest()]=p.name
 ref=tokens(names[0].read_text())
 df=out/'downloads';df.mkdir(exist_ok=True)
 with (out/'inventory.csv').open('w',newline='')as log:
  w=csv.writer(log);w.writerow(['source','sha256','LF','CRLF','matches','tokens','deltas'])
  for p in paths[3:]:
   s=p.read_text();h=hashlib.sha256(p.read_bytes()).hexdigest();key=known.get(h,allfiles.get(h,''))
   allfiles[h]=p.name
   t=tokens(s)
   diff=[]
   if len(s)>60000:
    diff=align(ref,t)
    if not key and not align(tokens(names[2].read_text()),t):key="tempo.cpp (tokens)"
   w.writerow([p.name,h,len(s),len(s)+s.count('\n'),key,len(t),len(diff)])
   print(p.name,len(s)+s.count('\n'),key or '-',len(t),len(diff))
if __name__=='__main__':inventory()

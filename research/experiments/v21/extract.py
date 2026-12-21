from pathlib import Path
import re,sys
def pages(i):
 s=Path(f'/tmp/ic21/papers/{i}.txt').read_text()
 return [' '.join(x.replace('-\n','').split()) for x in re.split('======PAGE [0-9]+======',s)[1:]]
def grab(i,key,n=3,l=420,offset=90):
 print('DOC',i,key)
 hits=set()
 for j,p in enumerate(pages(i)):
  f=re.search(key,p,re.I)
  if f:
   print(j+1,p[max(f.start()-offset,0):f.start()+l])
   hits.add(j)
   if len(hits)>=n:break
if __name__=='__main__':
 for spec in sys.argv[1:]:
  a,b,c,d=spec.split(':')
  grab(a,b,int(c),int(d))

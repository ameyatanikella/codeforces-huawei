from shadow import *
from struct import Struct
def model():
 return {(int(v[1]),int(v[2])):dict(zip(cols,map(float,v[3:])))for q in (f/'pairfit.txt').read_text().splitlines()if (v:=q.split())[0]=='coeff'}
def show():
 m=model()
 for k,a in m.items():
  print(k,' '.join('%s%+.2f'%(p,r)for p,r in a.items()if abs(r)>.06))
def cases():
 keys=cols+targets;d=len(keys)
 readone=Struct('f'*(len(fields)+d*2))
 files=sorted((g/'shadowset').glob('*_shadow.log'))
 for src in files:
  for row in readone.iter_unpack(src.read_bytes()):yield src.name,row[:4],row[4:4+d],row[4+d:]
def oracle():
 r={}
 for name,(f1,h,d,r0),a,b in cases():
  k=int(f1*4)
  u=r.setdefault(k,[0]*11)
  for j,x in enumerate([1,a[-4],b[-4],(not a[-4])and b[-4],a[27],b[27],a[-2],b[-2],d==12,a[-3],b[-3]]):u[j]+=x
 for k,a in sorted(r.items()):print(k,a[0],' '.join('%.3f'%(x/a[0])for x in a[1:]))
if __name__=='__main__':
 show();oracle()

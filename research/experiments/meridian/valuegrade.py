from lategrade import *
import inspect
def models():
 ret=[]
 for i in range(8):
  for t in (D/('value%d.txt'%i)).read_text().splitlines():
   if not t.startswith('weights'):continue
   a=t.split();k=str(i)+a[2]+a[3]
   if k[0]in '0136' and k[1]in '01' and k[-1]in '02':
    ret.append((k,[(int(j),float(x))for j,x in (u.split('=')for u in a[4:-1])]))
 return ret
if __name__=='__main__':
 a=inspect.getsource(grade)
 a=a.replace('  return key,ref,gain,cheap,.5*ref+.25*gain,.5*ref+.25*cheap','''  x[30]=min(.25,max(-.25,margin+adjust));x[31]=min(.3,peak);x[32]=max(0.,bill)
  x[33]=min(.55,adjust);x[34]=min(0.,margin)
  return [key,ref,gain]+[sum(x[j]*w for j,w in a)for _,a in allmodels]''')
 a=a.replace('range(6)','range(3+len(allmodels))')
 a=a.replace('print(mode,n,','print(allmodels[mode-3][0]if mode>=3 else mode,n,')
 allmodels=models()
 exec(a)
 grade()

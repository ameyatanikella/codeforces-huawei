from panel import *
import struct
d=defaultdict(lambda:[0]*8)
for p in (B/'branchsample').glob('*.dat'):
 for x in struct.iter_unpack('40f',p.read_bytes()):
  if x[3]>0:continue
  for key in [('phase',int(x[0]*6)),('age',int(min(14,x[37]))),('loss',int(min(10,max(0.,-x[4]*10))))]:
   a=d[key]
   a[0]+=1;a[1]+=int(x[36]);a[2]+=x[37];a[3]+=x[38];a[4]+=x[39]>0.0001
   a[5]+=x[39];a[6]+=x[16];a[7]+=x[1]
print('kind value n accepted% turns expansions improve% sumGain/scal meanBill/scal heat')
for (k,z),(n,w,u,e,h,g,c,t) in sorted(d.items()):
 if not w:continue
 print(f'{k:5} {z:2} {n:6} {w/n*100:6.1f} {u/n:5.2f} {e/n:5.2f} {h/n*100:5.1f} {g:8.2f} {c/n:+.3f} {t/n:.3f}')

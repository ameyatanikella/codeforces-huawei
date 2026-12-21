import os,struct,math
from pathlib import Path
f=(Path(os.environ['D'])/'seq121.bin').open('rb')
lo=[math.inf]*16;hi=[-math.inf]*16;count=[0]*16
while h:=f.read(16):
    id,g,ph,n=struct.unpack('iiii',h)
    raw=f.read(n*68)
    if g>14: continue
    for j,col in enumerate(list(zip(*struct.iter_unpack('17f',raw)))[1:]):
        lo[j]=min(lo[j],min(col));hi[j]=max(hi[j],max(col))
        count[j]+=sum(1 for v in col if abs(v)>2.001)
for i in range(16):print(i,round(lo[i],4),round(hi[i],4),count[i])

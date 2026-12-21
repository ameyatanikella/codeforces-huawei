from pathlib import Path
import csv,os,random,sys
names="mix push used incoming wake step stay span valid trend phase lag novelty travel level slope middle aim ramp price pulse fall pivot credit rate depth blend trust value walk memory width".split()
groups=[range(11),range(11,17),range(17,26),range(26,32)]
middle='1'*len(names)
root='growing:VECTOR='
def assign(rng):
 rows=['v20','v27b','v36','counter',root+middle]
 for j in range(8):
  g=groups[j]if j<4 else range(32)
  while True:
   x=[0]*32
   for k in g:
    if rng.random()<(.6 if j<4 else .32):x[k]=rng.choice([-1,1])
   if not any(x):continue
   a,b=(root+''.join(str(1+s*e)for e in x)for s in (1,-1))
   if a not in rows and b not in rows:break
  rows.extend([a,b])
 return rows
if __name__=='__main__':
 name,tl,content,exp=sys.argv[1:]
 R=random.Random(int(exp))
 prog=Path('bench.py').read_text().replace('name,tl,panels,*other=sys.argv[1:]','panels,other=content,[]').replace('order=arms.copy();','order=assign(R);')
 exec(prog)

from orthogonal import *
def summarize(tags):
 data={}
 for tag in tags:
  x=raw(tag);assert len(x)==25 and not set(x).intersection(data)
  data.update(x)
 def diff(row,i):
  return sum((1 if z>>i&1 else -1)*v[0] for z,v in row.items())/16
 rows=measures(data)
 dst=k/('effects_'+(tags[0]if len(tags)==1 else 'combined')+'.csv')
 with dst.open('w')as fp:
  w=csv.writer(fp)
  w.writerow('factor count delta se positive logSteps logAccepted trimmed half1 half2 max_adjusted_p'.split())
  cols=[[diff(r,i)for r in data.values()]for i in range(16)]
  rng=random.Random(37923001);n=len(data)
  norm=[sum(t*t for t in col)**.5+1e-12 for col in cols]
  null=[]
  for run in range(4096):
   signs=[rng.choice([-1,1])for _ in range(n)]
   null.append(max(abs(sum(a*b for a,b in zip(signs,r)))/d for r,d in zip(cols,norm)))
  for i,v in enumerate(cols):
   trim=max(1,len(v)//16)
   pv=(1+sum(x>=abs(sum(v))/norm[i]for x in null))/(1+len(null))
   w.writerow(rows[i]+[st.mean(sorted(v)[trim:-trim]),st.mean(v[::2]),st.mean(v[1::2]),pv])
 print('balanced design',len(data),'inputs',dst)
 print('axis      delta      se    trimmed   half1  half2   p across axes')
 for row in sorted(csv.DictReader(dst.open()),key=lambda r:-abs(float(r['delta']))):
  print('%14s %+.4f %.4f %+.4f %+.4f %+.4f %.4f'%(row['factor'],*[float(row[k]) for k in 'delta se trimmed half1 half2 max_adjusted_p'.split()]))
def track():
 a=raw('lkortho_a');b=raw('lkortho_b')
 effects=measures(a);selected=[(i,1 if v>0 else -1)for i,(t,c,v,s,*_)in enumerate(effects)if abs(v)>1.35*s]
 if not selected:print('No large directions in first sample');return
 d=[]
 for q in b.values():
  d.append(sum(y[0]*sum(z*(1 if row>>i&1 else -1)for i,z in selected)/16 for row,y in q.items()))
 print('held out signed sum of first-sample directions',selected,'%.4f SE %.4f'%(st.mean(d),st.stdev(d)/5))
if __name__=='__main__':summarize(['lkortho_a'])

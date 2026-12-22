from common import *
def parts(row):
 f=lambda k:float(row[k])
 risk=-.002*f('risk');bill=-f('cost')/f('budget');sc=math.log(f('points'))
 return [f('points'),risk,bill,sc-risk-bill]
def compared(row,t):
 u=parts(row[t]);a=parts(row['dunlin']);b=parts(row['dunlin~'])
 ref=[(y+z)*.5 for y,z in zip(a,b)]
 d=[25*(u[0]-ref[0])]
 d.extend(25*(u[j]-ref[j])*ref[0]for j in range(1,4))
 return d
def explain(tags,ns):
 d=read(tags);print('delta   risk   bill   gain  SE_total from score components linearized. win correlation risk/bill/gain')
 for n in ns:
  rows=[compared(row,n)for row in d.values()]
  z=list(zip(*rows));print('%17s'%n,' '.join('%+.3f'%st.mean(x)for x in z),'%.3f'%(st.stdev(z[0])/math.sqrt(len(rows))),[round(st.correlation(z[0],t),2)for t in z[1:]])
def dispersion(tags):
 d=read(tags)
 p=[]
 for (tag,c),m in d.items():
  def load(u):return list(map(int,(g/tag/(c+'_'+u+'.out')).read_text().split()))
  a=load('dunlin');b=load('dunlin~')
  sa,sb=parts(m['dunlin']),parts(m['dunlin~'])
  if sa[0]<sb[0]:a,b=b,a;sa,sb=sb,sa
  if sa[0]==sb[0]:continue
  da=dict(zip(a,a[1:]+[0]));db=dict(zip(b,b[1:]+[0]))
  ra={u:i for i,u in enumerate(a)};rb={u:i for i,u in enumerate(b)}
  changes=sum(da[u]!=db[u]for u in a);r=[abs(ra[u]-rb[u])for u in a]
  p.append([25*(sa[0]-sb[0]),changes/len(a),st.mean(r)/len(a),st.median(r),sum(x>=25 for x in r)/len(a)]+[25*sa[0]*(v-w)for v,w in zip(sa[1:],sb[1:])])
 print('nontied N,delta25,changed links%,rel distance,median absolute distance,>25%,risk,bill,gain')
 for z in [p,sorted(p)[len(p)*3//4:]]:
  print(len(z),*[round(st.mean(x),4)for x in zip(*z)])
if __name__=='__main__':
 x=sys.argv[1:]or['lkctl_a','lkctl_b']
 d=read(x);choices=sorted(set.intersection(*[set(r)for r in d.values()]))
 explain(x,[n for n in choices if '~'not in n]);dispersion(x)

from both import *
from suture import flags
b=Path('bin/sparrow')
def report(tags):
 data=defaultdict(dict);checks=changes=total=0
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   c=r['case'];n=r['name'];s=float(r['points']);assert s>0,(c,n)
   if not n.startswith('suture:'):continue
   h=(b/tag/(c+'_'+n+'.log')).read_text().splitlines()
   marker=next(u for u in h if u.startswith('brace '))
   it,ac,fan,close,gap,checked,protected,avail=map(int,marker.split()[1:])
   assert 0<ac<=it and close>=gap
   k=int(n.split(':')[1])
   if k&4096:assert checked==protected//256+avail//512
   checks+=checked;changes+=gap;total+=close
   if k<8192:continue
   row,sign,model,chain,actual=map(int,next(u for u in h if u.startswith('mask ')).split()[1:])
   assert k==8192+row
   expected=sum(v for i,v in enumerate([model,4,8,chain,64,128,256,1024])if sign>>i&1)if row!=16 else 0
   assert expected==actual
   data[tag,c][row]=(sign,model,chain,25*s,100*math.log(it),100*math.log(ac))
 print(len(data),'profiles, checks',checks,'changed',changes,'/',total)
 if not data:return
 diffs=defaultdict(list)
 for (tag,c),a in data.items():
  assert len(a)==17 and len(set(r[1:3]for r in a.values()))==1
  assert all((a[i][0]^a[i+1][0])==255 for i in range(0,16,2))
  sg=[[1 if a[j][0]>>k&1 else -1 for j in range(16)]for k in range(8)]
  assert all(sum(p*q for p,q in zip(x,y))==16*(i==j)for i,x in enumerate(sg)for j,y in enumerate(sg))
  for i,name in enumerate(flags):
   x=[sum(a[j][u]*sg[i][j]for j in range(16))/8 for u in (3,4,5)]
   diffs[name].append(x)
   if i in (0,3):diffs[name+str(a[0][1 if i==0 else 2])].append(x)
 print('term n gain SE W L logwork logaccepted')
 for n,g in diffs.items():
  if len(g)<2:continue
  y,it,ac=zip(*g)
  print('%-15s %d %+.4f %.4f %2d %2d %+.2f %+.2f'%(n,len(y),st.mean(y),st.stdev(y)/len(y)**.5,sum(z>1.e-7 for z in y),sum(z< -1.e-7 for z in y),st.mean(it),st.mean(ac)))
if __name__=='__main__':report(sys.argv[1:])

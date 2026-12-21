from paired import *
b=Path('bin/sparrow')
def analyze(tags):
 a=stack(tags,'dunlin_min')
 record=defaultdict(list)
 for (tag,c),q in a.items():
  for nm,v in q.items():
   if not nm.startswith('orchard:'):continue
   assert v
   k=int(nm.split(':')[1])
   line=next(t for t in (b/tag/(c+'_'+nm+'.log')).read_text().splitlines()if t.startswith('orchard '))
   m,it,ac,n,j,ar,h,t,ck,val=map(float,line.split()[1:])
   assert m==k and 0<=j<=n and 0<=h<=ar<=t and ((k&65536)==0 or n==ck)
   record[k].append([it,ac,n,j,ar,h,t,ck,val])
 print('orchard valid',sum(map(len,record.values())),'cycle checks',int(sum(v[7]for r in record.values()for v in r)))
 print('rule n stepsM acceptsK pulses cycle share recovery%')
 for k in sorted(record):
  it,ac,n,j,ar,h,t,ck,val=map(sum,zip(*record[k]))
  print('%6d %3d %6.2f %6.2f %7d %5.1f %5.1f'%(k,len(record[k]),it/len(record[k])/1.e6,ac/len(record[k])/1.e3,n,100*ar/max(1,t),h*100/max(1,ar)))
 def key(k):return k if isinstance(k,str)else 'orchard:'+str(k)
 def measure(label,i,j):
  vals=[]
  for q in a.values():
   if not all(key(t)in q for t in i+j):continue
   def score(arms):return st.mean(q[key(t)]for t in arms)
   vals.append(25*(score(i)-score(j)))
  if len(vals)>1:print('%-27s %3d %+.4f (%.4f) %d+'%(label,len(vals),st.mean(vals),st.stdev(vals)/len(vals)**.5,sum(x>0 for x in vals)))
 base=[0,1,2,4,8,16,32,64,128,256,512,1024,1034,8192,8232,16384]
 for shift,s in [(2048,'reverse'),(4096,'inactive')]:
  measure('attraction vs '+s,base,[k+shift for k in base])
 measure('all vs cycle',[512],[0])
 measure('best vs history',[1],[2])
 for v in ['v38_original','v36d','spinnaker','whimbrel_min','swan_min','goldcrest_min',0,1,1034,8232,32768]:
  measure(str(v)+' vs Dunlin',[v],['dunlin_min'])
if __name__=='__main__':analyze(sys.argv[1:])

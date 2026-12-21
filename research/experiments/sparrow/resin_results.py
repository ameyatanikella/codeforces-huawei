from paired import *
b=Path('bin/sparrow')
def analyze(tags):
 a=stack(tags,'dunlin_min')
 record=defaultdict(list)
 for (tag,c),q in a.items():
  for nm,v in q.items():
   if not nm.startswith('resin:'):continue
   assert v
   k=int(nm.split(':')[1])
   line=next(t for t in (b/tag/(c+'_'+nm+'.log')).read_text().splitlines()if t.startswith('resin '))
   m,it,ac,n0,n1,t,u,w0,w1,c0,c1=map(int,line.split()[1:])
   assert m==k and t==n0+n1 and n0>=w0>=0 and n1>=w1>=0 and w0+w1<=ac and ((m&4096)==0 or u==t)
   record[k].append([it,ac,t,u,n1,w0,w1,c0,c1])
 print('resin valid',sum(map(len,record.values())),'root checks',sum(v[3]for r in record.values()for v in r))
 print('policy n stepsM high% success% low yield high yield')
 for k in [0,16,32,8,24,40,15,31,47,2056,2072,2088,2063,2079,2095,256,512,263,519,8192]:
  if k not in record:continue
  it,ac,t,u,n1,w0,w1,c0,c1=map(sum,zip(*record[k]))
  print('%4d %3d %6.2f %5.1f %5.1f %7.2f %7.2f'%(k,len(record[k]),it/len(record[k])/1.e6,n1*100/max(1,t),100*(w0+w1)/max(1,t),w0*100000/max(1,c0),w1*100000/max(1,c1)))
 def key(k):return k if isinstance(k,str)else 'resin:'+str(k)
 def measure(label,i,j):
  vals=[]
  for q in a.values():
   if not all(key(t)in q for t in i+j):continue
   def score(arms):return st.mean(q[key(t)]for t in arms)
   vals.append(25*(score(i)-score(j)))
  if len(vals)>1:print('%-28s %3d %+.4f (%.4f) %d+'%(label,len(vals),st.mean(vals),st.stdev(vals)/len(vals)**.5,sum(x>0 for x in vals)))
 for label,x in [('all',[0,1,2,4,7,8,9,15,72,79,1032,1039,2056,2063]),('surplus',[1032,1039,2056,2063]),('closure',[0,1,2,4,7,8,9,15,72,79])]:
  for name,j in [('random',[k+32 for k in x]),('inverted',[k+16 for k in x]),('baseline',[8192])]:
   measure(label+' vs '+name,x,j)
 measure('fixed broader vs narrow',[512],[256])
 measure('fixed broader vs regular',[512],[8192])
 measure('fixed full vs quick',[519],[263])
 for v in ['v38_original','v36d','spinnaker','kagu_min','myna_min','macaw_min',8192,8,2063]:
  measure(str(v)+' vs Dunlin',[v],['dunlin_min'])
if __name__=='__main__':analyze(sys.argv[1:])

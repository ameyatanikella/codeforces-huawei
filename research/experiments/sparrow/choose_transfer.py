"""How much of the local signal identifies good entries versus bad ones?
Units are observed points on the preliminary judge. A tie in the local
ordering gets chronological priority at the top, reverse at the bottom.
"""
from predict import *
def analyze(start,end,tags,exclude=()):
 o=order0();keys=[k for k in list(o)[start:end]if k not in exclude];m=len(keys)//5
 truth=receipts(end);y=[o[k] for k in keys];n=len(y)
 assert n==end-start-len(exclude)
 cases={(t,c):h for t in tags for c,h in panel(t,keys).items()}
 assert len(cases)==25*len(tags)
 print(start+1,end,*tags,'n',n,'m',m,'excluded',*exclude)
 data=raw(cases,keys)
 for field in ['score','rank','lower bill']:
  ix=sorted(range(n),key=lambda i:-data[field][i])
  a,b,c=ix[:m],ix[m:-m],ix[-m:];j=ix[0]
  def gain(g,h):
   def series(ind):return [sum(t)/len(ind)for t in zip(*(truth[keys[i]]for i in ind))]
   x=[u-v for u,v in zip(series(g),series(h))]
   return '%+.4f (%.4f) %2d+'%(sum(x),5*st.stdev(x),sum(z>1.e-7 for z in x))
  print('%-10s first %-11s %+.3f top-mid %s mid-low %s within mid r %+.3f'%(field,keys[j],y[j]-st.mean(y),gain(a,b),gain(b,c),corr([data[field][i]for i in b],[y[i]for i in b])))
  print('top',','.join(keys[i]for i in a),'bottom',','.join(keys[i]for i in c))
if __name__=='__main__':
 s,e=map(int,sys.argv[1:3])
 for omit in [[],['swan']]if s==75 else [[]]:analyze(s,e,sys.argv[3:],omit)

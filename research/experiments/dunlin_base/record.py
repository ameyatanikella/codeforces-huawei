from lab import *
types='heat braid fan quick ordinary repair'.split()
fields='steps accepted visited cached tested charged last retry won available same free ticks deep gain earn effort level direct score best price total dummy'.split()
def scan(tag='survey',arm='meter'):
 profiles=read([tag])
 P=[];M=[]
 for (name,c),row in profiles.items():
  q=(g/name/(c+'_'+arm+'.log')).read_text()
  p=[];m=[]
  for line in q.splitlines():
   a=line.split()
   if not a:continue
   if a[0]=='P':
    assert len(a)==len(fields)+2
    p.append(dict(zip(fields,map(float,a[2:])),t=int(a[1]),case=c,final=float(row[arm]['points'])))
   elif a[0]=='M':
    m.append(dict(zip('call tried ok source net turn'.split(),map(float,a[3:])),t=int(a[1]),op=types[int(a[2])],case=c))
  assert len(p)==10 and len(m)==60
  P+=p;M+=m
 return P,M
def tally(q,k):return sum(t[k]for t in q)
def frac(q,x,y):return tally(q,x)/max(1,tally(q,y))
def analyze(q):
 p,m=q
 print('period stepsM calls% memo% depth retry/success repair_ms free% debt heat stable% score_best_live score_final_best')
 for i in range(10):
  a=[t for t in p if t['t']==i];z=[t for t in m if t['t']==i and t['op']=='repair']
  fmt=lambda x:'%.3f'%x
  print(i,*map(fmt,[tally(a,'steps')/len(a)*1e-6,100*tally(z,'tried')/tally(a,'steps'),100*frac(a,'cached','visited'),tally(a,'last')/max(1,tally(z,'ok')),frac(a,'won','retry'),tally(a,'effort')*1e3/len(a),100*frac(a,'free','ticks'),frac(a,'total','ticks'),frac(a,'level','ticks'),100*frac(a,'same','available'),st.median(x['best']-x['score']for x in a),st.median(x['final']-x['best']for x in a)]))
 print('period method proposedM triedM acceptedK incumbent_updates net_log gain_over_abs_percent')
 for l,r in [(0,3),(3,7),(7,10)]:
  for n in types:
   a=[x for x in m if l<=x['t']<r and x['op']==n];j=len(p)//10
   print(l,n,*[round(v,4)for v in (tally(a,'call')*1e-6/j,tally(a,'tried')*1e-6/j,tally(a,'ok')*.001/j,tally(a,'source')/j,tally(a,'net')/j,100*frac(a,'net','turn'))])
if __name__=='__main__':analyze(scan())

from common import *
def verify(name):
 ids={v:i for i,v,*_ in csv.reader(open(f/'official.tsv'),delimiter='\t')}
 s={v:[float(r['points']) for r in csv.DictReader((f/(i+'.csv')).open())] for v,i in ids.items()}
 for n in ['dunlin','spoonbill']:s[n]=[float(r[n])for r in csv.DictReader(open(f/'comparison.csv'))]
 for n,v in [('Kagu','kagu_g23'),('Kagu repeat','kagu_repeat402987961_g23')]:
  s[n]=[float(r['points'])for r in csv.DictReader(open(root/'research/results/official_results.csv'))if r['version']==v]
 def mean(*a):return list(map(st.mean,zip(*(s[n]for n in a))))
 s['controls']=mean('dunlin','dunlin00a','spoonbill','spoonbillb')
 s['Kagu mean']=mean('Kagu','Kagu repeat')
 assert set(map(len,s.values()))=={25}
 print(name,'points',round(sum(s[name]),6))
 for n in ['controls','dunlin','spoonbill','Kagu','Kagu mean','pathlk34','pathlk36','pathlk42','pathlk44']:
  if n not in s or n==name:continue
  z=[a-b for a,b in zip(s[name],s[n])]
  w=sum(d>1.e-7 for d in z);l=sum(d<-1.e-7 for d in z)
  print('%11s %2d/%2d/%d %+.4f (without best %+.4f, without worst %+.4f)'%(n,w,l,len(z)-w-l,sum(z),sum(z)-max(z),sum(z)-min(z)))
if __name__=='__main__':verify(sys.argv[1])

"""Measure two-factor terms on the randomized complementary designs.
Products are aliased within a single design. Random sign and column
permutations vary by generated case, so reserve independent replications.
These are diagnostics, with no claim about the significance of a winner."""
from hemlock_results import *
from itertools import combinations
pairs=list(combinations(range(16),2))
def calculate(tags):
 rows=load(tags)
 result=defaultdict(list)
 for (t,c),arms in rows.items():
  p=[];a=[]
  for i in range(32):
   k='hemlock:'+str(i)
   assert len(arms[k])==1
   line=next(x for x in (b/t/(c+'_'+k+'.log')).read_text().splitlines()if x.startswith('hemlock '))
   m=int(line.split()[2])
   p.append(25*arms[k][0][0])
   a.append(tuple(1 if m>>j&1 else -1 for j in range(16)))
  assert len(set(a))==32
  for i,j in pairs:
   signs=[r[i]*r[j]for r in a]
   assert sum(signs)==0
   result[i,j].append(sum(x*y for x,y in zip(signs,p))/16.)
 assert len(rows)==25*len(tags)
 return result
def names(k):return ','.join(factorNames[i]for i in k)
def summarize(tags):
 first=calculate(tags[:2]);second=calculate(tags[2:]) if len(tags)>2 else None
 def score(k):return abs(st.mean(first[k]))/max(1e-7,st.stdev(first[k]))
 order=sorted(pairs,key=score,reverse=True)
 print('Half the high-minus-low change in slope. Within each group the same 50 inputs are used.')
 print('terms\tfirst SE second SE')
 for k in order[:9]:
  print(names(k),*['%+.4f %.4f'%brief(r[k])for r in [first,second]if r])
 if second:
  for top in [4,8,12,24,len(order)]:
   sample=[sum((1 if st.mean(first[k])>=0 else -1)*second[k][j] for k in order[:top])/top for j in range(50)]
   print('top',top,'sign agrees',sum(st.mean(first[k])*st.mean(second[k])>0 for k in order[:top]),'test %+.4f %.4f'%brief(sample))
 with (d/('hemlockPairs'+str(25*len(tags))+'.csv')).open('w')as out:
  w=csv.writer(out);w.writerow(['first_var','second_var','discovery','SE']+(['confirmation','SE']if second else []))
  for i,j in order:w.writerow([factorNames[i],factorNames[j],*brief(first[i,j])]+(list(brief(second[i,j]))if second else []))
if __name__=='__main__':summarize(sys.argv[1:])

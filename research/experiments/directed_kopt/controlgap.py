from forwardcheck import *
def estimate(tags):
 d=read(tags)
 which=[n for n in ('dunlin','kaguc','spoonbill','judge403035776','v38')if n+'~'in next(iter(d.values()))]
 print('duplicate scatter per 25 tests and mean margin against four repeated controls')
 control=which[:-1]
 for n in which:
  v=[];w=[];uc=[]
  for (_,_),row in d.items():
   x=lambda t:float(row[t]['points'])
   a,b=x(n),x(n+'~');v.append(a-b)
   avg=st.mean([x(t+suf)for t in control for suf in ('','~')])
   w.append((a+b)*.5-avg);uc.append(a)
  print('%16s SD %.3f MAD %.3f ties %d/%d vs controls %+.3f'%(
   n,st.stdev(v)*5,st.mean(map(abs,v))*25,sum(abs(y)<1.e-7 for y in v),len(v),st.mean(w)*25))
 for tag in tags:
  q=[p.read_text().splitlines()for p in (g/tag).glob('*.runtime')]
  print(tag,len(q),'single measurements',sum(len(t)==1 for t in q),'slow profiles',sum(float(t[-1].split()[-1])>2.85 for t in q))
if __name__=='__main__':estimate(sys.argv[1:])

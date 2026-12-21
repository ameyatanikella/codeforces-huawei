from build import *
from panel import read
from polarbench import record,labels
import statistics as st,csv,math
feat='width pressure gain error mix head scant flux slack crush demand sparse light gap'.split()
def run(tags):
 z=kagu()
 z=replace(z,'struct LinkHistory{',(D/'texture45.inc').read_text()+'\nstruct LinkHistory{')
 a=' texture.measure();printf("'+('%.8g '*len(feat))+'\\n",'+','.join('texture.'+k for k in feat)+');return 0;'
 z=replace(z,' makeCandidates();\n vector<pair<string,vector<int>>>seeds;', ' makeCandidates();\n'+a+'\n vector<pair<string,vector<int>>>seeds;')
 compile_one('texture45',z)
 p=D/'texture45.tsv'
 have={r.split()[0] for r in p.read_text().splitlines()}if p.exists()else set()
 def calc(c):
  f=B/(c+'.in')
  with f.open() as t:return c,sp.check_output([B/'texture45'],stdin=t,text=True).strip()
 todo=sorted({c for tag in tags for c in read(tag)}-have)
 with concurrent.futures.ThreadPoolExecutor(5)as pool,p.open('a')as w:
  for c,out in pool.map(calc,todo):print(c,out,file=w)
 print(len(todo),'inputs')
def vals():
 return {t.split()[0]:dict(zip(feat,map(float,t.split()[1:])))for t in (D/'texture45.tsv').read_text().splitlines()}
def inspect(tag):
 x=vals()
 cases=[(x[c],tr)for c,tr in record(tag)]
 print('cases',len(cases))
 for k in feat:
  a=[d[k]for d,_ in cases]
  v=sorted(a);q=len(v)//5
  cor=[]
  for i,n in enumerate(labels):
   y=[max(-1.4,min(1.4,t[i][0]))for _,t in cases]
   r=st.correlation(a,y)
   cor.append((abs(r),n+('%+.2f'%r)))
  print('%9s %.3g %.3g %.3g'%(k,v[q],v[len(v)//2],v[-q]),*([z for _,z in sorted(cor,reverse=True)[:3]]))
if __name__=='__main__':
 if sys.argv[1]=='run':run(sys.argv[2:])
 else:inspect(sys.argv[1])

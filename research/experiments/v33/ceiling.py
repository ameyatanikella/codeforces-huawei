import csv,statistics,os,subprocess as sp
from pathlib import Path
b=Path(os.environ['BINDIR'])
s=Path('base.cpp').read_text()
x=s[:s.index('int main(')]+Path('fusion.inc').read_text()+Path('ceiling.inc').read_text()+'''
int main(int argc,char**argv){
''' +s[s.index(' readAll();\n N=(int)readInt();'):s.index(' double maxRowS=0;')]+'''
 FILE*f=fopen(argv[1],"r");vector<int>p(N);
 for(int& i:p){if(fscanf(f,"%d",&i)!=1)return 1;--i;}
 if(!validOrder(p))return 2;
 jointPrice();State a;a.init(p);
 double charge=0;
 for(int i=1;i<N;i++){
  if(!canBeAdj(p[i-1],p[i]))return 3;
  charge+=.25*fuse[p[i-1]][p[i]];
 }
 if(baseBill*INV_B+charge>a.cost*INV_B+1.e-12)return 5;
 double q=max(1.,Qsum+a.G);
 printf("%lld %lld %.14f %.12f %.12f\\n",baseBill,a.cost,charge,dualUpper(q,false),dualUpper(q,true));
}
'''
Path('ceiling.cpp').write_text(x)
sp.run(['g++','-std=c++20','-march=native','-O3','ceiling.cpp','-o',b/'ceil'],check=True)
path=Path('../research_v20/bench_shadow_holdout')
rows=[]
for z in csv.DictReader(open('standardC.csv')):
 if z['arm']!='v27b':continue
 p=path/z['file']
 y=sp.check_output([b/'ceil',(Path(os.environ['SAVED']) if 'SAVED' in os.environ else b/'ordersC')/(p.stem+'_v27b.out')],stdin=open(p),text=True)
 w,c,paid,upper,upper2=map(float,y.split())
 B=int(z['B']);r=float(z['points'])
 assert int(c)==int(z['cost'])and r<=upper2+1e-8 and upper2<=upper+1e-8
 rows.append([p.name,r,w/B,c/B,paid,upper,upper2,upper2-r])
with open('ceiling.csv','w')as f:
 writer=csv.writer(f);writer.writerow('case base pair_floor bill join_charge loose priced gap'.split());writer.writerows(sorted(rows))
print('totals',*[sum(v[k] for v in rows)for k in (1,5,6,7)])
print('gaps <.001, <.01, <.10',*[sum(v[-1]<t for v in rows)for t in (.001,.01,.1)])
for v in sorted(rows,key=lambda x:-x[-1])[:6]:print(v[0],*map(lambda x:round(x,4),v[1:]))

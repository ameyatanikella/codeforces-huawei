from pathlib import Path
import os,itertools,csv,subprocess,math,statistics as st
from collections import defaultdict
b=Path('/tmp/ic28')
s=Path('release_weave.cpp').read_text()
s=s[:s.index('int main(')]+'int main(int argc,char**argv){\n T_START=chrono::steady_clock::now();\n'+s[s.index(' readAll();\n N=(int)readInt();'):s.index(' double maxRowS=0;')]
s+='''
 vector<State>pool;
 for(int z=1;z<argc;z++){
  FILE*f=fopen(argv[z],"r");if(!f)return 1;
  int u;vector<int>p;
  while(fscanf(f,"%d",&u)==1)p.push_back(u-1);
  fclose(f);
  State a;a.init(p);if(!validOrder(p)||a.cost>B)return 2;
  pool.push_back(a);
 }
 auto points=[](State&s){return 100.*exp(s.F())/U;};
 for(int i=0;i<(int)pool.size();i++)for(int j=i+1;j<(int)pool.size();j++){
  State a=pool[i],b=pool[j];if(a.F()<b.F())swap(a,b);
  double init=points(a);State c=a;
  weave(a,b,14,1.e9);splice(c,b,1.e9,N,1.);
  printf("%d %d %.10f %.10f %.10f\\n",i,j,init,points(a),points(c));
 }
}
'''
(b/'crossbench.cpp').write_text(s)
subprocess.run(['g++','-std=c++20','-march=native','-O3',b/'crossbench.cpp','-o',b/'crossbench'],check=True)
sets=[('orders','v20'),('orders','v27b'),('orders','v28')]
for name,col in [('weave',3),('splice',4)]:
 if name=='weave':
  q=defaultdict(list)
  with open('crossbench.csv','w')as f:
   w=csv.writer(f); w.writerow('file first second best_parent weave splice'.split())
   for src in sorted(Path('../research_v20/bench_shadow_holdout').glob('*.in')):
    paths=[b/x/(src.stem+'_'+arm+'.out') for x,arm in sets]
    data=subprocess.check_output([b/'crossbench',*paths],stdin=src.open(),text=True)
    for t in data.splitlines():
     i,j,initial,merged,spliced=t.split()
     a,c=sets[int(i)][1],sets[int(j)][1]
     w.writerow([src.name,a,c,initial,merged,spliced])
     q[(a,c)].append([a,c,float(initial),float(merged),float(spliced)])
 for k,rows in q.items():
  gain=[x[col]-x[2]for x in rows]
  print(k,name,'pairs',len(gain),'better',sum(t>1e-9 for t in gain),'gain',round(sum(gain),7),'largest',round(max(gain),7))

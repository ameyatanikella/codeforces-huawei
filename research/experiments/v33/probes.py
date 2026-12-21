from pathlib import Path
import os,sys,subprocess as sp,csv,concurrent.futures as cf,statistics as st
b=Path(os.environ['BINDIR'])
p=Path('base.cpp').read_text()
q=p[:p.index('int main(')]+Path('project.inc').read_text()+'''
int main(int argc,char**argv){
 T_START=chrono::steady_clock::now();
''' + p[p.index(' readAll();\n N=(int)readInt();'):p.index(' double maxRowS=0;')]+'''
 FILE *r=fopen(argv[1],"r");vector<int>p(N);
 for(int &x:p){if(fscanf(r,"%d",&x)!=1)return 1;--x;}fclose(r);
 State final;final.init(p);
 double end=final.F();double gap=0,raw=0;
 FILE *f=fopen(argv[2],"r");
 double t,q; vector<State>bag;vector<double>scores;
 while(fscanf(f,"%lf%lf",&t,&q)==2){
  for(int &x:p)if(fscanf(f,"%d",&x)!=1)return 1;
  State s;s.init(p);bag.push_back(s);scores.push_back(q);
  raw=max(raw,s.F()-end);
 }
 auto diff=[&](double d){return 100*(exp(end+d)-exp(end))/U;};
 for(int k:{1,2,4,8}){
  int done=0,better=0,improved=0;
  double start=elapsed();gap=0;
  for(int j=0;j<(int)bag.size();j++){
   auto&s=bag[j];BEST_F=scores[j];bool ok=project(s,k,1.);
   done++;
   if(ok){better++;if(BEST_F>end+1e-12)improved++;gap=max(gap,BEST_F-end);}
  }
  printf("%d %d %d %d %.9f %.9f %.8f\\n",k,done,better,improved,diff(raw),diff(gap),elapsed()-start);
 }
}
'''
Path('probe.cpp').write_text(q)
for name in ['probe','sampler']:
 sp.run(['g++','-std=c++20','-O3','-march=native',name+'.cpp','-o',b/name],check=True)
root=b/'eval';root.mkdir(exist_ok=True)
def test(p):
 out=root/(p.stem+'.out');log=root/(p.stem+'.raw')
 with p.open('rb')as fi,out.open('wb')as fo,log.open('wb')as fe:sp.run([b/'sampler'],stdin=fi,stdout=fo,stderr=fe,env=dict(os.environ,ROUTE_TL='1.8'),check=True)
 assert 'valid: yes'in sp.check_output([b/'score',p,out],text=True)
 with p.open('rb')as f:res=sp.check_output([b/'probe',out,log],stdin=f,text=True)
 return [[p.name,*l.split()]for l in res.splitlines()]
with cf.ThreadPoolExecutor(7)as pool:rows=sum(pool.map(test,sorted(Path('../research_v20/bench_shadow_holdout').glob('*.in'))),[])
with open('projection.csv','w')as f:
 w=csv.writer(f);w.writerow('input width tested intermediate final rawGap gain wall'.split());w.writerows(rows)
for k in ['1','2','4','8']:
 group=[r for r in rows if r[1]==k]
 print(k, *[round(sum(float(r[i])for r in group),6) for i in range(2,8)],'cases',sum(float(r[-2])>0 for r in group))

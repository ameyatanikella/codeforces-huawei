from pathlib import Path
import csv,os,math,concurrent.futures as cf,subprocess,statistics as st
exec(open('base.py').read())
b=Path(os.environ['BINDIR'])
s=Path('release_b.cpp').read_text()
pre('static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){','''static int kind,wasLong;
static long attempts[3],closed[3],strict[3],improved[3];
static double taken[3];
static void tally(const State&s,int h,int old,double before,int now,double f){
 ++closed[h];
 if(!old&&!now&&s.F()>before+1e-12)++strict[h];
 if(BEST_F>f+1e-12)++improved[h],taken[h]+=100*(exp(BEST_F)-exp(f))/U;
}''')
rep('int span=limit+n;', 'int span=limit+n;bool far=false;')
rep('    applyMove(s,h);w.update(s,h,p);return true;', '    if(!span||t>=limitF)kind=1;applyMove(s,h);w.update(s,h,p);return true;')
rep('best=gain;more=h;remain=val;', 'far=!span||t>=limitF;best=gain;more=h;remain=val;')
rep('if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;', 'if(chainStep(s,w,more,remain,price,pressure,depth-1)){if(far)kind=1;return true;}')
rep('applyMove(t,h);swap(s,t);w.init(s);return true;', 'wasLong=d>0;applyMove(t,h);swap(s,t);w.init(s);return true;')
pre('   if(i<N&&hole(s,win,i,coins[rng.next()&4095]*heatH/invT,price)){','''   ++attempts[0];int prior=win.total;double f=BEST_F,before=s.F();''')
rep('    accepted++;if(!win.total)offerBest(s);\n   }\n   continue;', '''    accepted++;if(!win.total)offerBest(s);
    if(wasLong)tally(s,0,prior,before,win.total,f);
   }
   continue;''')
rep('auto rescue=[&](double bump){','auto rescue=[&](double bump,bool softGate=false){')
rep('rescue(recoverW*pressure*total);','rescue(recoverW*pressure*total,true);')
pre('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     kind=0;int prior=win.total;double f=BEST_F,before=s.F();
     ++attempts[1];if(softGate)++attempts[2];''')
rep('      ++accepted;if(!win.total)offerBest(s);','''      ++accepted;if(!win.total)offerBest(s);
      if(kind)tally(s,1,prior,before,win.total,f);
      if(softGate)tally(s,2,prior,before,win.total,f);''')
pre(' fputs(buf.c_str(),stdout);',''' for(int i=0;i<3;i++)fprintf(stderr,"%ld %ld %ld %ld %.12g\\n",attempts[i],closed[i],strict[i],improved[i],taken[i]);''')
put(b/'mechanism.cpp')
subprocess.run(['g++','-std=c++20','-O3','-march=native',b/'mechanism.cpp','-o',b/'mechanism'],check=True)
def one(p):
 out=b/(p.stem+'_detail.out')
 with p.open('rb')as fi,out.open('wb')as fo:
  r=subprocess.run([b/'mechanism'],env=dict(os.environ,ROUTE_TL='2.0'),stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,check=True)
 assert 'valid: yes'in subprocess.check_output([b/'score',p,out],text=True)
 return [[p.name,k,*row.split()]for k,row in zip(['long_slot','opposite','window'],r.stderr.splitlines())]
with cf.ThreadPoolExecutor(7)as pool:
 rows=sum(pool.map(one,sorted(Path('../research_v20/bench_shadow_holdout').glob('*.in'))),[])
assert len(rows)==75
with open('mechanism.csv','w')as f:
 w=csv.writer(f);w.writerow('file kind attempts closed strict record points'.split());w.writerows(rows)
for k in ('long_slot','opposite','window'):
 print(k,*[sum(int(z[j])for z in rows if z[1]==k)for j in range(2,6)],round(sum(float(z[6])for z in rows if z[1]==k),6))

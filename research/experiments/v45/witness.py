"""Extract an enumerated legal witness and independently rescore every observed alternative."""
from pathlib import Path
import subprocess,csv
b=Path('bin/v45_study').resolve()
d=Path(__file__).resolve().parent
out=Path('research/results/v45/witness').resolve()
out.mkdir(exist_ok=True)
# Same deterministic instance distribution as draw_test. Require a strict gain
# even over the entire eligible input sample, with a previously unobserved edge.
s=(d/'draw_test.cpp').read_text()
a='   comb+=newPath;'
s=s.replace(a,a+'''
   if(ok&&newPath&&z&&validOrder(s.p)&&validOrder(original.p)){
    double top=original.F();
    int novel=0;
    bool edge[8][8]={};
    for(int h=-1;h<net.n;h++){
     vector<int> v=original.p;
     if(h>=0)copy_n(net.p[h],N,v.begin());
     if(validOrder(v))top=max(top,scoreF(v));
     for(int i=1;i<N;i++)edge[v[i-1]][v[i]]=true;
    }
    for(int i=1;i<N;i++)novel+=!edge[s.p[i-1]][s.p[i]];
    if(novel&&s.F()>top+1.e-6){
     printf("%d %lld %lld\\n",N,L0,B);
     for(int i=0;i<N;i++)printf("%.3f %lld %lld %lld\\n",Qv[i],O[i],PIN[i],POUT[i]);
     for(int i=0;i<N*N;i++)printf("%.3f%c",.001*(SR[i]&131071),i%N==N-1?10:32);
     for(int i=0;i<N*N;i++)printf("%.3f%c",.001*(SR[i]>>17),i%N==N-1?10:32);
     int m=0;for(auto&x:succ)m+=x.size();printf("%d\\n",m);
     for(int i=0;i<N;i++)for(int v:succ[i])printf("%d %d\\n",i+1,v+1);
     for(int i=0;i<N;i++)printf("%d %d\\n",lo[i]+1,hi[i]+1);
     for(int h=-2;h<net.n;h++){
      for(int i=0;i<N;i++)fprintf(stderr,"%d ",1+(h==-2?s.p[i]:h==-1?original.p[i]:net.p[h][i]));
      fprintf(stderr,"\\n");
     }
     return 0;
    }
   }''')
s=s.replace('for(int t=0;t<720;t++)','for(int t=0;t<12000;t++)').replace('#include "../v36/audit36.cpp"',f'#include "{d.parent}/v36/audit36.cpp"')
(b/'witness.cpp').write_text(s)
subprocess.run(['g++','-O2','-std=c++23',f'-DSOLVER="{b}/testing.cpp"',b/'witness.cpp','-o',b/'witness'],check=True)
r=subprocess.run([b/'witness'],capture_output=True,check=True)
f=out/'bridge.in'
assert r.stderr
f.write_bytes(r.stdout)
p=out/'order.out'
v=[]
for idx,l in enumerate(r.stderr.splitlines()):
 p.write_bytes(l.strip()+b'\n')
 res=subprocess.run([b/'scorer',f,p],capture_output=True,text=True)
 assert res.returncode in (0,1)
 v.append(['draw'if idx==0 else 'current'if idx==1 else 'sample'+str(idx-1),l.decode().strip(),res.stdout.splitlines()[0],float(res.stdout.split()[-1])])
assert v[0][3]>max(x[3]for x in v[1:])
p.write_text(v[0][1]+'\n')
with (out/'options.csv').open('w')as g:
 w=csv.writer(g);w.writerow(['kind','order','valid','points']);w.writerows(v)
print(len(v)-1,'sampled alternatives incl. working state',v[0],max(v[1:],key=lambda r:r[-1]))

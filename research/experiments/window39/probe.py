from pathlib import Path
import subprocess as sp,sys
from concurrent.futures import ThreadPoolExecutor
tag='v39c_width26' if sys.argv[1]=='v39c' else sys.argv[1]
d=Path('bin/window39')
s=Path('research/sources/former_names/solver_'+tag+'.cpp').read_text()
q=s.index('static void exactWindowDP')
tail=s.index('int main()',q)
a=s[q:tail].replace('if(maxC>20)return;','').replace('if(maxC>26)return;','')
bound=20 if tag=='v39b' else 26
a=a.replace(' vector<vector<int>>bitOf',f' fprintf(stderr," width=%d",maxC);if(maxC>{bound})return;\n vector<vector<int>>bitOf')
a=a.replace('if((k&7)==0&&elapsed()>=deadline)return{};', 'if((k&7)==0&&elapsed()>=deadline){fprintf(stderr," timeout=%d",k);return{};}')
a=a.replace('if((int)nxtL.size()>=MAX_ST)return{};', 'if((int)nxtL.size()>=MAX_ST){fprintf(stderr," cap=%d",k);return{};}')
a=a.replace('if((int)nxtL.size()>MAX_ST){','if((int)nxtL.size()>MAX_ST){fprintf(stderr," *%d",k);').replace('if(elapsed()>=deadline)return{};', 'if(elapsed()>=deadline){fprintf(stderr," timeout=%d",k);return{};}')
a=a.replace('  considerRoute(s,p);','  considerRoute(s,p);fprintf(stderr," (price=%.3f,cost=%.7f,valid=%d,pts=%.9f,best=%.9f,t=%.4f)",price,c*INV_B,validOrder(p),100*exp(scoreF(p))/U,100*exp(BEST_F)/U,elapsed());')
s=s[:q]+a+s[tail:]
s=s.replace('else exactWindowDP(cur,min(TL*0.25,elapsed()+0.45));','else exactWindowDP(cur,min(TL*.25,elapsed()+.45));fprintf(stderr," t=%.5f",elapsed());return 0;')
f=d/(tag+'probe.cpp');f.write_text(s);exe=f.with_suffix('')
sp.run(['clang++','-std=c++23','-O3','-march=native',f,'-o',exe],check=True)
def run(p):
 z=sp.run([exe],stdin=p.open('rb'),capture_output=True,timeout=12,check=True)
 return p.stem+z.stderr.decode().strip('\n')
with ThreadPoolExecutor(8) as e:
 for start in ('s1217a','contrast100'):
  files=sorted((Path('bin/cf_local/cases')/start).glob('p*_*.in'))
  print(start)
  for r in e.map(run,files):print(r,flush=True)

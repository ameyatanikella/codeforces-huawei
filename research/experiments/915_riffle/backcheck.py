from build import *
import os
s=(d/'reversearc_cpu.cpp').read_text().replace('static bool backarc(', 'static int ct[3];static bool backarc(').replace(' int a=s.pos[v],d=s.pos[u]+1;', ' ++ct[0];int a=s.pos[v],d=s.pos[u]+1;')
s=s.replace(' // CHECK','''
 ++ct[1];int tot=0;
 for(int t=0;t<N;t++){
  int x=path[t];tot+=w.multiplier[x]*WindowPenalty::distance(x,t);
  for(int j:pred[x])if(fresh.pos[j]>=t)abort();
 }
 if(!tot)ct[2]++;
 if(fresh.cost!=s.cost+chosen.dC||s.Gi+chosen.dGi!=fresh.Gi||s.Ei+chosen.dEi!=fresh.Ei||tot!=w.total+diff)abort();
''').replace(' fputs(buf.c_str(),stdout);',' fprintf(stderr,"checked %d %d %d\\n",ct[0],ct[1],ct[2]);fputs(buf.c_str(),stdout);')
src=d/'backcheck.cpp';src.write_text(s)
exe=d/'backcheck'
sp.run(['g++-16','-march=native','-std=c++23','-O3',src,'-o',exe],check=True)
for f in sorted(Path('bin/cf_local/cases/riffle14915').glob('*_s01*.in')):
 v=sp.run([exe],input=f.read_bytes(),capture_output=True,env=dict(os.environ,ROUTE_TL='1.3'))
 print(f.stem,v.returncode,v.stderr.decode().splitlines()[-1:] ,flush=True)
 assert v.returncode==0

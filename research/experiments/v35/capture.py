"""Record the first improving projection and count repair activity."""
from pathlib import Path
import os
D=Path(os.environ['D'])
for arm,name in [('v35b','obs'),('v27b','ref')]:
 s=Path('../../sources/former_names/solver_'+arm+'.cpp').read_text()
 s=s.replace('static bool chainStep','static long entries=0,visits=0,wins=0,rounds=0;\nstatic bool chainStep').replace(' int old=w.before(m);',' ++entries;int old=w.before(m);')
 if arm=='v35b':
  s=s.replace(' if(next[0]==n)return false;',' if(next[0]==n)return false;\n ++visits;')
  k=' offerBest(result);\n return true;'
  assert s.count(k)==1
  s=s.replace(k,''' if(!wins++){
  fprintf(stderr,"before\\n");
  for(auto a:{&BEST.p,&result.p}){for(int v:*a)fprintf(stderr,"%d ",v+1);fprintf(stderr,"\\n");}
  for(int v:s.p)fprintf(stderr,"%d ",v+1);
  fprintf(stderr,"\\n");
 }
'''+k)
 s=s.replace(' BADN=0;\n}', ' rounds+=iters;BADN=0;\n}')
 s=s.replace(' fputs(buf.c_str(),stdout);',' fprintf(stderr,"stats %ld %ld %ld %ld\\n",entries,rounds,visits,wins);\n fputs(buf.c_str(),stdout);')
 (D/(name+'.cpp')).write_text(s)

from pathlib import Path
import os
s=Path(os.environ['S']).read_text()
s=s.replace('static bool chainStep','static long calls=0;\nstatic bool chainStep').replace(' int old=w.before(m);',' ++calls;int old=w.before(m);')
s=s.replace(' double fraction=0;', ' int frame=0;double fraction=0;').replace('if(t>deadline)break;','if(t>deadline)break;')
k='   if(N>=20&&(iters&16383)==0){'
s=s.replace(k,'''   if(frac*20>=frame){
    int cnt=0;for(int i=0;i<N;i++)cnt+=BEST.p.empty()||s.p[i]!=BEST.p[i];
    fprintf(stderr,"%d %ld %ld %ld %g %g %g %g %g %d %d %g %g %g\\n",frame++,iters,accepted,calls,1e6/invT,price,pressure*1e6,exp(BEST_F)*100/U,exp(s.F())*100/U,win.total,cnt,s.G,s.E,s.cost*INV_B);
   }
'''+k)
Path(os.environ['D'],'trace.cpp').write_text(s)

from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text().replace('long accepted = 0, iters = 0;\n\tWindowPenalty','long accepted = 0, iters = 0;\n\tWindowPenalty')
s=s.replace('double frac = (t - start) * invDur;\n\t\t\tif (N >= 20','''double frac = (t - start) * invDur;
            if(mainPass && !(iters&65535)){
              static int past[505]={}, changed[505]={};
              static long before=0;
              int moved=0,unique=0;
              for(int k=0;k<N;k++){
                int a=s.p[k],b=s.at(k+1); if(past[a]!=b)moved++;
                unique+=changed[a];changed[a]=0;
                past[a]=b;
              }
              fprintf(stderr,"%.3f %d %d %ld %.5f %.4f %.5f %.5f %.5f %.5f %d\\n",frac,moved,unique,accepted-before,1e3/invT,price,pressure*4000,win.total*.25,s.F(),BEST_F,iters>0);
              before=accepted;
            }
            if (N >= 20''').replace('accepted++;\n\t\tif (!win.total','''if(mainPass){/* TEST */}
        accepted++;
        if (!win.total''')
build(s,'trace')

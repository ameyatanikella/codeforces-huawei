from pathlib import Path
import sys
d=Path(__file__).parent
for arm in sys.argv[1:]:
 s=(d/(arm+'_cpu.cpp')).read_text()
 s=s.replace(' long accepted=0,iters=0;', ''' long accepted=0,iters=0;
 static unsigned char seenEdge[505][505];
 static int lastEdge[505];
 long distinct=0,edits=0,improvements=0,late=0;
 double lastScore=BEST_F;
 fill_n(lastEdge,N,-1);''')
 s=s.replace('   if(t>deadline)break;\n   double frac=(t-start)*invDur;', '''   if(t>deadline)break;
   if(!(iters&16383)){
    for(int j=1;j<N;j++){
     int u=s.p[j-1],v=s.p[j];
     if(mirrored)swap(u,v);
     if(!seenEdge[u][v]){++distinct;seenEdge[u][v]=1;}
     edits+=lastEdge[u]!=v;lastEdge[u]=v;
    }
    if(BEST_F>lastScore+1e-12){
     ++improvements;late+=fraction>.80;lastScore=BEST_F;
    }
   }
   double frac=(t-start)*invDur;''')
 assert '++distinct;' in s
 s=s.replace('"%ld %ld %d\\n",iters,accepted,tide.at','"%ld %ld %d %ld %ld %ld %ld\\n",iters,accepted,tide.at,distinct,edits,improvements,late')
 (d/('nov'+arm+'.cpp')).write_text(s)

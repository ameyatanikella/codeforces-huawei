from pathlib import Path
import sys
from build import build
d=Path(__file__).parent
s=(d/'rank.cpp').read_text()
def cover(s,cond):
 # Keep a short rolling history of edges of the walk. Retain skipped probes
 # when the proposed primary edge is outside that history.
 s=s.replace('static int prevDepth;', '''static int prevDepth;
static unsigned char exposure[505][505];
static unsigned char epoch=1;''')
 s=s.replace('flow.observe(s,frac);','''{
     flow.observe(s,frac);
     if(++epoch==0)epoch=1;
     for(int k=1;k<N;k++){
      int x=s.p[k-1],y=s.p[k];if(mirrored)swap(x,y);
      exposure[x][y]=epoch;
     }
    }''')
 s=s.replace('else if(((index>>(q+1))&3)&&more.b)continue;', '''else if(((index>>(q+1))&3)&&more.b){
     int x=s.p[i-1],y=s.p[j];if(mirrored)swap(x,y);
     unsigned char age=epoch-exposure[x][y];
     if(COND)continue;
    }'''.replace('COND',cond))
 return s
v={'unseen':cover(s,'exposure[x][y]||q>8'),'recent':cover(s,'age<28||q>9'),'known':cover(s,'!exposure[x][y]||age>32')}
build(v,sys.argv[1:])

from pathlib import Path
import sys
from build import build
d=Path(__file__).parent
s=(d/'rank.cpp').read_text()
def phase(when):
 return s.replace('static int extraSteps;', 'static double progress;\nstatic int extraSteps;').replace('fraction=frac;', 'fraction=frac;progress=frac;').replace('if(t>=6&&t<32){', 'if(t>=6&&t<32&&('+when+')){')
def priority():
 # Use a successful slot to jump ahead of arbitrary alternatives
 # while preserving the original gap and direction of each probe.
 src=s.replace('  int choice=-1,other=-1;', '  static signed char favorite[505][505];int choice=-1,other=-1;').replace('   h=min(255,int(h)+16);','   h=min(255,int(h)+16);favorite[u][v]=t+1;')
 return src.replace('   int z=limit==n?', '''   int orig=t;
   if(t>=0&&span==10){
    int f=favorite[u][v]-1;
    if(f>0){
     int r=t/2;if(!r)r=f;else if(r==f)r=0;
     z0=r%10;len=1+r/10;orig=2*r;
    }
   }
   int z=limit==n?''').replace('if(t>=6&&t<32){','if(orig>=6&&orig<32&&t>0){').replace('int q=t/2;', 'int q=orig/2;').replace('reward(t/2-(t<0));','reward(orig/2-(t<0));').replace('t<0?-1:t/2;', 't<0?-1:orig/2;')
v={'late':phase('progress>.48'),'early':phase('progress<.63'),'priority':priority()}
build(v,sys.argv[1:])

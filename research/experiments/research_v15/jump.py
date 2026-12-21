from build import *
from math import log
a=P('worm.inc').read_text()
a=replace(a,'for(int it=0;it<length;it++){','''static double gum[4096];
   if(!gum[0])for(int i=0;i<4096;i++)gum[i]=-log(-log((i+.5)/4096.));
   int width=length%1000,depth=length/1000;
   for(int step=0;step<depth;step++){
   Move keepMove;int keepNext=-1,keepDW=0;
   double bestDraw=-1.e300,keepValue=0;
   for(int it=0;it<width;it++){''')
a=replace(a,'double coin=rng.uni();','double noise=gum[(r>>12)&4095];')
a=replace(a,'if(coin>=fastAccept((z+pressure*prev)*(invT/temp)))continue;','if((z+pressure*prev)*(invT/temp)+noise<=bestDraw)continue;')
a=replace(a,'if(dw==WindowPenalty::forbidden||coin>=fastAccept((z-pressure*dw)*(invT/temp)))continue;', 'if(dw==WindowPenalty::forbidden||(z-pressure*dw)*(invT/temp)+noise<=bestDraw)continue;')
a=replace(a,'int newBlock=s.at(s.pos[next]+1);','''bestDraw=(z-pressure*dw)*(invT/temp)+noise;keepNext=next;keepDW=dw;
     keepMove=m;keepValue=d;
   }
   if(keepNext<0 || bestDraw < -16)break;
   int dw=keepDW,next=keepNext;Move m=keepMove;double d=keepValue;
   int newBlock=s.at(s.pos[next]+1);''')
s=P('worm.cpp').read_text().replace(P('worm.inc').read_text(),a)
s=s.replace('"LEN","128"','"LEN","6048"').replace('"FREQ","512"','"FREQ","1024"')
assert 'keepMove' in s
P('jump.cpp').write_text(s)

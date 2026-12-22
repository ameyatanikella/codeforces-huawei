"""Eliminate compile-time switches before compacting larger candidate solvers."""
from group_moves import *
import likelihood
def narrow():
 z=(root/'research/sources/former_names/solver_pathlk47.cpp').read_text()
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub(' static constexpr int plan=2;double phase=0;', ' double phase=0;')
 sub('if(!plan||(!(plan&64)&&phase>.71)||((plan&32)&&depth!=prevDepth))return false;', 'if(phase>.71)return false;')
 sub('int span=plan&16?4:plan&512?1:2;', 'int span=2;')
 z=cut(z,'   bool join=(plan&4)?turn==0:turn==1;', '   for(int ix=0;ix<width;ix++){', '   bool join=turn==1;if(turn&&top>0)break;\n')
 z=cut(z,'     for(int e=0;e<((plan&8||plan&256)?2:1);e++){','      int a=join?J:g-ka,','     {\n      int ka=1,kb=1;\n')
 z=cut(z,'  auto attemptBoth=[&](){return depth&&two.search','  if(more.b){')
 sub('if(!(two.plan&128)&&attemptBoth())return true;', 'if(depth&&two.search(s,w,g,room,price,pressure,depth))return true;')
 assert 'plan&'not in z
 return z
def price(mode,parent=None):
 assert mode in (1,4,65,69,2049,2053)
 z=parent or narrow()
 coef=(k/'better_coef.txt').read_text().split()
 pre=source('calendar')
 body=source('likelihood')
 body=body[body.index('struct Likelihood{'):body.index('   double p=mode&128')]
 body=body.replace('COEFFICIENTS',','.join(coef)).replace(' int mode=0;','').replace(' double peak=0;','').replace('  if(!mode||N<50)return;\n  double t=elapsed();','  if(N<50)return;')
 body+='   double p=1./(1.+exp(-z));\n'
 shape='sqrt(p)'if mode&64 else 'min(.46,p)'if mode&2048 else 'p'
 body+='   chance[i][j]='+shape+''';
  }
 }
 double value(int u,int v)const{return mirrored?chance[v][u]:chance[u][v];}
} likely;
'''
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void makeCandidates(){',pre+body+'static void makeCandidates(){')
 sub('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();edgePrices(1.0/QG_EST);likely.init();')
 if mode&1:
  sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','''if(frac>=.12&&frac<.959){
     relief.update(s,frac);
     double slope=.086*scal*clamp((.945-frac)*5.4,0.,1.);
     for(int u=0;u<N;u++)for(int v=0;v<N;v++)relief.rebate[u][v]+=float(slope*likely.value(u,v));
    }''')
 if mode&4:
  sub('-.002*((e>>19)*.001)-res[x]-bid[y];','-.002*((e>>19)*.001)-res[x]-bid[y]+.19*scal*likely.value(x,y);')
  sub('return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)-.19*scal*likely.value(x,y);')
 return z

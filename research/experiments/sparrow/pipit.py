"""Pipit on Sora. Recovered from the preserved Pipit, Grebe and Avocet sources."""
from petrel import *
from ruff import ruff0
def soften(z):
 z=ruff0(z,incoming='.078')
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub('fill_n(score[i],N,-20.723266f);','fill_n(score[i],N,0.f);')
 sub('score[i][j]=log(1.e-9+m*h);','score[i][j]=log(1.+80.*m*h);')
 sub('if(bands.active)value=.1*value+bands.at(u,v)-2.15*(i+1==j);','if(bands.active)value+=.55*bands.at(u,v);')
 sub('clamp(bands.at(u,v),-8.,0.)','bands.at(u,v)')
 sub('nextBand=.218;','nextBand=.189;')
 sub('frac<.91&&(frac>=nextBand||(bands.active&&bands.rev!=mirrored))','frac<.88&&frac>=nextBand')
 return z
def pipit():return soften(sora())
if __name__=='__main__':
 src=pipit()
 path=b/'pipit.cpp'
 if path.exists():assert path.read_text()==src
 else:path.write_text(src)
 print('pipit',len(src))

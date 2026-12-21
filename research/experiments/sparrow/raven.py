from relief import *
def raven(z):
 z=relief(z)
 k=z.index('struct Relief{')
 h=z.index('} relief;',k)
 a=z[k:h].replace(' int mode=0;', '').replace('  mode=atoi(envs("MODE","0"));','')
 for l,r in [('(mode&1?12:mode&2?96:32)','32'),('(mode&4?-.05:mode&8?.11:.035)','.035'),('if(!base||mode&128)','if(!base)'),('mode&16?.42:mode&32?.97:.76','.76'),('((mode&512)?.8:.958)-frac','.958-frac'),('if(mode&1024)strength=-.36;',''),('(mode&64?.25:.70)','.70')]:
  a=a.replace(l,r)
 assert 'mode' not in a
 z=z[:k]+a+z[h:]
 z=z.replace('(relief.mode&256?.52:.12)','.12')
 return z
if __name__=='__main__':ship('raven',raven(swift(rook())),390)

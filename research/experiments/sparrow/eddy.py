from relief import relief
from goshawk import *
def eddy(z):
 z=relief(z)
 a=z.index('struct Relief{');e=z.index('} relief;',a)+len('} relief;')
 body=(d/'eddy.inc').read_text()
 z=z[:a]+body+z[e:]
 z=z.replace('adjustAt=frac+.052;','adjustAt=frac+relief.step;')
 z=z.replace('if(frac>=(relief.mode&256?.52:.12)&&frac<.959)relief.update(s,frac);','''if(frac>=.12&&frac<.935){
     if(relief.mode&2097152)purse.reset();
     relief.update(s,frac);
     if(relief.mode&2097152)purse.fresh();
    }''')
 z=z.replace(' purse.reset();closeWindows();',' relief.show();purse.reset();closeWindows();')
 assert z.count('relief.update')==1 and 'relief.show' in z
 return z
if __name__=='__main__':(b/'eddy.cpp').write_text(eddy(goshawk()))

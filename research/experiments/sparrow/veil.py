from bridge import *
from relief import relief
def veil(z):
 z=relief(special(z))
 a=z.index('struct Relief{');e=z.index('} relief;',a)+len('} relief;')
 body=(d/'veil.inc').read_text()
 i=body.index(' bool close(');k=body.index(' void show()',i)
 stem=body[i:k];head=stem[:stem.index('{')].lstrip()
 close=stem.replace(head,'bool Veil::'+head[5:])
 z=z[:a]+body[:i]+' '+head+';\n'+body[k:]+z[e:]
 z=z.replace('struct Survival{',close+'\nstruct Survival{')
 z=z.replace('adjustAt=frac+.052;','adjustAt=frac+relief.step;')
 z=z.replace('frac>=(relief.mode&256?.52:.12)&&frac<.959)relief.update(s,frac);','frac>=.12&&frac<.959)relief.update(s,frac,1/invT);')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&2047))relief.scan(s);
   if(soft&&relief.strength&&!(relief.mode&524288)){
    int reps=relief.mode&1048576?12:relief.mode&2097152?1:4;
    for(int j=0;j<reps;j++)accepted+=relief.close(s,win,rng,price,invT,pressure);
   }
   if(soft&&frac>=archStart''')
 z=z.replace(' purse.reset();closeWindows();',' relief.show();purse.reset();closeWindows();')
 assert z.count('Veil::close') and 'relief.update(s,frac,1/invT)' in z and 'relief.close' in z
 return z
if __name__=='__main__':(b/'veil.cpp').write_text(veil(efficient(hawk())))

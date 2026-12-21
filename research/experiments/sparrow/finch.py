from swift import *
def hull(z):
 z=coil(z)
 z=z.replace('int mode,forward[505]','static constexpr int mode=5; int forward[505]').replace('coil.mode=atoi(envs("MODE","3"));','')
 z=z.replace('double mark[505];int next[505];','double mark[505];').replace('next[a]=b;','').replace('next[s.p.back()]=-1;','')
 z=z.replace('mode&8?38:mode&16?74:58','58').replace('mode&32?.18:.48','.48')
 z=z.replace('if(mode&2)return gap==1?1:h>1?h:2;','').replace('if(mode&128)return gap==1?(h>1?h:1):(h>1?1:2);','')
 z=z.replace('if(coil.mode&64){copy_n(coil.forward,N,coalFwd);copy_n(coil.backward,N,coalBwd);}','')
 z=z.replace('t>=0&&(coil.mode&1)','t>=0').replace('coil.mode&256?40:30','30').replace('h>1&&(mode&4)','h>1')
 return z
def finch(z):
 z=swift(z)
 z=z[:z.index('struct Purse{')]+z[z.index('static void anneal('):]
 z=z.replace('purse.fresh();','').replace('purse.reset();','').replace('if(!(iters&4095))purse.sample(s);','')
 z=z.replace(' int at=2048,full[32768];',' double rate;int at=2048,full[32768];')
 z=z.replace('  return at-full[index(', '  return gain<rate&&at-full[index(')
 z=z.replace('  extension=recovery/invT;', '  tide.rate=1.28/invT;extension=recovery/invT;')
 return hull(z)
if __name__=='__main__':ship('finch',finch(rook()),315)

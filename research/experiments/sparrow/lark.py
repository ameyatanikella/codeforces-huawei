from echo import *
from kite import kite
def nofour(z):
 # Pair of crossed cuts provided very few accepted states in this family.
 z=z[:z.index('static inline bool four(')]+z[z.index('static inline bool fourPrec('):]
 z=z[:z.index('static int crossed[')]+z[z.index('// Rotating three cuts i -> j -> k -> i.'):]
 z=z.replace('swap(merit[i][j],merit[j][i]);','')
 z=z[:z.index(' scan=2;term=.6;')]+z[z.index(' const double live='):]
 z=z[:z.index('  }else if(shortlist && (rng.s>>60)')]+z[z.index('  }else if(shortlist && int((rng.s>>60)'):]
 z=z.replace('if(mode){pairCuts(s,u);pairCuts(s,(u+1)%N);}','').replace('pairCuts(s,u);pairCuts(s,(u+1)%N);','')
 z=z.replace('mode+fq','15').replace('const int fq=15-mode;','')
 return z.replace('xc[i]=0;','')
def lighter(z,variant):
 z=nofour(z)
 z=z.replace('kmask=atoi(envs("MODE","0"));','kmask='+str(variant)+';')
 z=z.replace('int mode=kmask&1?0:1,width=4,bias=6;','')
 z=z.replace('GRate=kmask&1?1024:256','GRate=1024')
 if variant==43:
  z=z[:z.index('  if(kmask&256&&a&128)')]+z[z.index('\n }\n int j=s.pos[v];if(i==j',z.index('if(kmask&256&&a&128)')):]
  z=z[:z.index(' if(ref>=0&&(kmask&128))')]+z[z.index(' uint32_t l=junction[u][v]'):]
  z=z.replace('if(kmask&384)memcpy(prevkite,chronicle.parent,sizeof(prevkite));','').replace('static int prevkite[505][16];','').replace('if((kmask&2)&&','if(').replace('ref>=0&&(kmask&8)','ref>=0')
  z=z[:z.index('   if(kmask&4)oldP=')]+'''   chance=frac<.42?10:13;
'''+z[z.index('   if(soft&&frac>=reflect'):]
  z=z.replace('kmask=43;','').replace('coalP=3,kmask','coalP=3')
 return z.replace('xc[i]=0;','')
def signal(z):
 z=echo(z).replace('echo.start(atoi(envs("MODE","1")))','echo.start(5)')
 z=z[:z.index('  strength=mode&4?')]+'''  strength=.78;
'''+z[z.index('  bright=frac>=.096;'):]
 z=z[:z.index('  if(mode&128)return fade')]+z[z.index('  return min(1.,(.13*fade'):]
 z=z.replace('if((echo.mode&1)&&echo.bright)','if(echo.bright)')
 z=re.sub(r'  if\(\(echo.mode&2\).*?\n  \}', '',z,flags=re.S)
 z=re.sub(r'    if\(\(echo.mode&2048\).*?\n    \}', '',z,flags=re.S)
 z=re.sub(r'  if\(\(echo.mode&1024\).*?\n|   if\(echo.mode&64.*?\n', '',z)
 return z.replace('xc[i]=0;','')
def lark():
 return signal(lighter(kite(swift(rook())),43))
if __name__=='__main__':ship('lark',lark(),250)

from shrike import *
from osprey import flex
def sieve(z):
 z=efficient(z)
 z=z.replace(' double boundary=-0.9926;', ''' int mode=0,evals=0,paidTotal=0,passed=0;
 double ratio=.56,boundary=-.9926,total=0;
 void init(){mode=atoi(envs("MODE","0"));}
 void step(double f){
  ratio=mode&1?.32:mode&2?.82:mode&4?1.16:.56;
  if(mode&8)ratio*=.45+f;
  if(mode&16)ratio*=1.45-f;
  if(mode&32)ratio*=f<.38?.5:1.;
  if(mode&64)ratio*=clamp(.32+1.55*f,.44,1.27);
  if(mode&128)ratio*=clamp(flow.turn*3.,.55,1.33);
  if(mode&256)ratio*=clamp(1.4-flow.turn*2.,.53,1.25);
 }
 void show(long n,long acc){
  fprintf(stderr,"sieve %ld %ld %d %d %d %.4f\\n",n,acc,evals,paidTotal,passed,total);
 }
''')
 z=z.replace('  if(raw+coin<bump-1.78*scal)return false;', '''  if(mode&512&&frac<origin)return paid;
  if(mode&1024&&paid&&frac<.23)return true;
  if(raw+coin<bump-(mode&2048?1.1:1.78)*scal)return false;
  if((mode&4096)&&!paid&&raw+coin-bump<-.7*scal)return false;
  ++evals;paidTotal+=paid;''')
 z=z.replace('  bool accept=key>=boundary;', '''  if(mode&8192)key+=1.55*paid;
  if(mode&16384)key-=2.*bump/scal;
  if(mode&32768)key-=1.1*min(1.,coin/scal);
  if(mode&65536)key+=.5*h-.4*g;
  if(mode&131072)key+=.7*clamp(m.dC*price*INV_B/scal,-1.,1.);
  if(mode&262144)key-=.8159*clamp(m.dC*price*INV_B/scal,-1.,1.);
  if(mode&524288)key-=.35*(c-a)/N;
  if(mode&1048576)key+=.29*(c-a)/N;
  if(mode&2097152)key+=.32*(min(c-b,b-a)==1);
  bool accept=key>=boundary;
  passed+=accept;total+=key;''')
 z=z.replace('.0022*(accept-(.56)*paid)','(mode&4194304?.0005:mode&8388608?.009:.0022)*(accept-ratio*paid)')
 z=z.replace(' const double curve=0.11,',' filter0.init();\n const double curve=0.11,')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   filter0.step(frac);''')
 z=z.replace(' purse.reset();closeWindows();',' filter0.show(iters,accepted);purse.reset();closeWindows();')
 assert 'filter0.init' in z and 'void step(double f)' in z and 'accept-ratio*paid' in z
 return z
if __name__=='__main__':
 for label,code in [('sieve',hawk()),('gauze',kestrel()),('snare',flex(hawk()))]:(b/(label+'.cpp')).write_text(sieve(code))

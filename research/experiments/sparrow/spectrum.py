"""Identify structural contributions and interactions in one shared
implementation. Every design row comes paired with its complement.
The configurations are for local experiments only."""
from aim import *
from shrike import efficient
names='four alternate hold echo gate fan history early depth tight discount timeout recovery heat memo reply mirror acceptOld sparse fourWide price middle nearest sample cap target priceLink archive'.split()
def assemble():
 z=efficient(clean_h(),'.56*(.45+frac)')
 ref=linnet()
 # Use live switches for all design features on both sides of a pair.
 def change(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 h=ref[ref.index('struct Echo{'):ref.index('struct LinkHistory{')]
 change('struct LinkHistory{',h+'struct LinkHistory{')
 change('purse.fresh();\n relief.init();','purse.fresh();echo.start(5);\n relief.init();')
 change('if(!(iters&4095))purse.sample(s);','if(!(iters&4095)){purse.sample(s);if(BIT(3))echo.see(s,frac);}')
 change('  int k=count++;\n  while(k&&key[k-1]<value){','''  if(echo.bright)value+=echo.strength*echo.belief(u,v);
  int k=count++;
  while(k&&key[k-1]<value){''')
 a='static inline bool fan(';e='// For an attempted exchange'
 fund=ref[ref.index(a):ref.index(e)]
 fund=fund.replace('if((v<0||s.at(i)==v))','if(BIT(1)&&(v<0||s.at(i)==v))').replace('if(ref>=0){','if(ref>=0&&BIT(2)){')
 z=z[:z.index(a)]+fund+z[z.index(e):]
 change('const int mode=1,width=4,bias=6;','const int mode=BIT(0)?1:0,width=4,bias=6;')
 change('pairCuts(s,u);pairCuts(s,(u+1)%N);','if(mode){pairCuts(s,u);pairCuts(s,(u+1)%N);}')
 change('const int chance=8, GRate=256;', 'int chance=8,GRate=BIT(13)?1024:256;')
 change('   if(soft&&frac>=reflect','''   if(BIT(5))chance=frac<.42?10:13;
   if(BIT(8))layers=frac<.45?6:13;
   if(BIT(17))oldP=frac<.32?(BIT(6)?1:3):(BIT(6)?3:5);
   if(soft&&frac>=reflect''')
 change('oldP=4;', 'oldP=BIT(6)?2:4;')
 change('origin=.12;', 'origin=BIT(7)?.04:.12;')
 change('limitR=.5;', 'limitR=BIT(9)?.31:.5;')
 change('weightR=.9;', 'weightR=BIT(10)?.70:.9;')
 change('timeoutR=17;', 'timeoutR=BIT(11)?6:17;')
 change('recovery=2.18;', 'recovery=BIT(12)?1.49:2.18;')
 change('if(cell.when&&cell.key==index&&tide.at-cell.when<4800','if(BIT(14)&&cell.when&&cell.key==index&&tide.at-cell.when<4800')
 change('tc=reply.entries(s,g,options,tc);','if(BIT(15))tc=reply.entries(s,g,options,tc);')
 change('if(soft&&frac>=reflect&&frac<.956','if(BIT(16)&&soft&&frac>=reflect&&frac<.956')
 change('if(d+grant+radiusW*scal<=bump&&d+coin+1.78*scal<=bump)', 'if(d+grant+radiusW*scal<=bump&&(!BIT(4)||d+coin+1.78*scal<=bump))')
 change('if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump)&&precedenceBlock(s,m))','if((BIT(4)?filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump):d+grant>bump)&&precedenceBlock(s,m))')
 change('if(soft&&frac>=archStart','if(!BIT(18)&&soft&&frac>=archStart')
 change('if(soft&&dual.mode','if(!BIT(18)&&soft&&dual.mode')
 change('nextK=30;stepK=5;', 'nextK=BIT(19)?42:30;stepK=BIT(19)?7:5;')
 change('initprice=0.71,', 'initprice=BIT(20)?.35:.71,')
 change('double nextMerge=.625;', 'double nextMerge=BIT(21)?.625:1.2;')
 change('(4*arcs<N?6:13)', '(4*arcs<N?(BIT(22)?10:6):(BIT(22)?8:13))')
 change('const int freq=8;', 'const int freq=BIT(23)?13:8;')
 change('strength=.76;', 'strength=BIT(24)?.76:.45;')
 change('factor=2.09,', 'factor=BIT(25)?2.52:2.09,')
 change('price=1.0+initprice*extra*','price=1.0+(BIT(26)?clamp((s.cost*INV_B-.76)*3.7,0.,1.):initprice)*extra*')
 change('chronicle.active=mobility>.26*N*N&&M<2*N;', 'chronicle.active=BIT(27)||(mobility>.26*N*N&&M<2*N);')
 return z
def design(z):
 for j,name in enumerate(names):assert 'BIT('+str(j)+')' in z,(j,name)
 z=z.replace('static int N;', '''static unsigned spec;
static inline bool BIT(int k){return spec>>k&1u;}
static int N;''')
 z=z.replace(' propagateWindows();',''' propagateWindows();
 int row=atoi(envs("MODE","0"));
 RNG design((B^(0x72572e389cabcb63ULL*(3+row/2)))+rng.s);
 for(int warm=0;warm<11;warm++)design.next();
 spec=unsigned(design.next()>>19)^(row%2?-1u:0u);
 fprintf(stderr,"mask %u\\n",spec);''')
 z=z.replace('purse.reset();closeWindows();','fprintf(stderr,"metric %ld %ld\\n",iters,accepted);purse.reset();closeWindows();')
 assert 'metric %ld' in z
 return z
if __name__=='__main__':
 z=design(assemble())
 (b/'spectrum.cpp').write_text(z)
 print('spectral',len(names),len(z))

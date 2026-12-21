from kagu import *
labels='recover limit extension depth cuts heat price pressure quick fan fan_rate active coal credit diversity placebo'.split()
def experiment():
 z=kagu()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int oldP=2,GAP=6,coalP=3;', (d/'switchback.inc').read_text()+'\nstatic int oldP=2,GAP=6,coalP=3,oldFan=2;')
 sub('if(int(a>>46&7)<oldP','if(int(a>>46&7)<oldFan')
 sub(' propagateWindows();',''' propagateWindows();
 int trial=atoi(envs("MODE","0"));
 rng.s^=0x5ba8126557971a63ULL*(trial+1);
 swatch.start((B^rng.s)+0x62123541ULL*trial);''')
 sub('(.72*(.45+frac))','((.72+.18*swatch.sign(0))*(.45+frac))')
 sub('   layers=frac<.44?12:12;', '''   swatch.read(s,win,iters,accepted,frac);
   limitR=.50+.18*swatch.sign(1);
   recovery=1.63+.46*swatch.sign(2);
   layers=12+4*swatch.sign(3);
   nextK=30+8*swatch.sign(4);
   activeP=4+3*swatch.sign(11);
   coalP=6+2*swatch.sign(12);
   weightR=.82+.14*swatch.sign(13);
   caution=.30+.22*swatch.sign(14);''')
 sub('   chance=frac<.42?10:11;', '   chance=(frac<.42?10:11)+3*swatch.sign(10);')
 sub('   oldP=3+(frac<.45?-1:1)*1;', '''   oldP=3+(frac<.45?-1:1);
   oldFan=oldP+swatch.sign(9);
   oldP+=swatch.sign(8);''')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=(1.-.085*swatch.sign(5))/(T0*pow(Tend/T0,frac)*exp(adj));
   if(shortlist&&mainPass)price*=1.+.038*swatch.sign(6);
   if(soft)pressure*=1.+.28*swatch.sign(7);''')
 sub('purse.reset();closeWindows();', 'swatch.read(s,win,iters,accepted,1.);swatch.show();purse.reset();closeWindows();')
 assert z.index('struct WindowPenalty{')<z.index('struct Switchback{')and z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=experiment();print(len(z),len(labels))
 if 'inspect'not in os.environ:(b/'switchback.cpp').write_text(z)

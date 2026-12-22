from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_soundings.cpp').read_text()
s=s.replace('static int retries;', 'static bool expandChain;\nstatic int retries;').replace('retries=3;', 'retries=expandChain?3:1;')
a=s.index('  if(fraction>=origin){')
b=s.index('  Move m;',a)
if name=='strait914':
 s=s[:a]+'''  if(expandChain&&fraction>=origin){
   bool late=fraction>.57;
   layers=late?16:8;
   extension*=late?1.6:1.12;
   jitterR=.14*scal/65536;
  }
''' +s[b:]
 s=s.replace('   double cutoff=N', '''   // Dense precedence graphs or moderate position windows leave fewer
   // independent moves. Spend more work on each blocked reconnection.
   expandChain=M>=3*N||(mobility>.12*N*N&&mobility<.42*N*N);
   double cutoff=N''')
elif name=='recurve914':
 s=s[:a]+s[b:]
 s=s.replace('static int retries;', '''// Share experience among rotations of comparable length and loss.
struct Rate{int tries[2],hits[2];};
static Rate rates[24];
static int retries;''')
 s=s.replace('     prevDepth=fraction>=origin?layers:0;', '''     int bucket=min(3,4*(m.c-m.a)/N)+4*(m.b-m.a>m.c+1-m.b)+8*min(2,int(max(0.,-d/scal)*3));
     auto &z=rates[bucket];
     int&t=z.tries[0],&u=z.tries[1],&g=z.hits[0],&h=z.hits[1];
     if(t+u>=640)t/=2,u/=2,g/=2,h/=2;
     unsigned draw=twist.next()>>28;
     expandChain=fraction>=origin&&((draw&7)==0||((draw&7)>1&&
         (u<10||(t>=10&&(h+1.)*(t+32)>1.24*(g+1.)*(u+32)))));
     ++z.tries[expandChain];
     prevDepth=fraction<origin?0:expandChain?16:layers;
     extension=recovery*(expandChain?1.68:1.)/invT;
     jitterR=expandChain?.14*scal/65536:0;''')
 s=s.replace('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){', '''     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++z.hits[expandChain];''')
else:raise ValueError(name)
Path('bin/crest914/'+name+'.cpp').write_text(s)

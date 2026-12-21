from pathlib import Path
d=Path(__file__).parent
s=(d/'burst.inc').read_text()
s=s.replace(' V search(',''' A frozen;
 double keep=realvar("KEEP",.68),baseI=realvar("BASE",.73);
 V search(''')
s=s.replace('  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],z=a[h];\n  int dg=', '''  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],z=a[h];
  if(frozen[u]==x||frozen[v]==y||frozen[w]==z)return;
  int dg=''')
s=s.replace('  int checks=0,distance', '''  double skip=intensity<1?baseI:0.;
  frozen.fill(-1);
  if(skip>0)for(int k=0;k+1<n;k++)if(aim[a[k]]==a[k+1]&&dice.u()<keep)frozen[a[k]]=a[k+1];
  double release=realvar("RELEASE",.52),snapshot=0;
  double samples=min(640.,max(65.,duration*3200));
  int checks=0,distance''')
s=s.replace('  double acceptance=.04;', '  double acceptance=.04*pow(.036,skip);amplitude=.36*pow(.32,skip);')
s=s.replace('   double f=(t-stop+duration)/duration;', '''   double portion=(t-stop+duration)/duration;
   if(portion>=release&&release<1){frozen.fill(-1);release=2.;}
   double f=skip+(1.-skip)*portion;
   if(portion>snapshot){archive.push(a);snapshot+=1./samples;}''')
s=s.replace('  project(false);return best.empty()?p:best;', '''  project(false);if(!best.empty())archive.push(best.data());return best.empty()?p:best;''')
(d/'shared.inc').write_text(s)
s=(d/'global.inc').read_text().replace('   admitted+=add(u);children++;','''   admitted+=add(u);children++;
   if(children%8==0&&archive.count&&sec()+.04<stop){
    archive.apply(min(stop,sec()+.025));add(winner);
   }''')
s=s.replace('  if(pop.empty()){add(fallback);if(pop.empty())return;}','''  if(pop.empty()){add(fallback);if(pop.empty())return;}
  if(sec()+.025<stop){archive.apply(min(stop,sec()+.025));add(winner);}''')
s=s.replace('   passes++;','''   passes++;if(passes%6==0&&archive.count&&sec()+.04<stop){archive.apply(min(stop,sec()+.025));if(!winner.empty())z=winner;}''')
s=s.replace('add(winner);','if(!winner.empty())add(winner);')
(d/'global2.inc').write_text(s)
s=(d/'flux.cpp').read_text().replace('local.inc"', 'archive.inc"\n#include "shared.inc"').replace('global.inc','global2.inc').replace('limit*.98','limit*.957')
s=s.replace(' fprintf(stderr,"stats', ''' archive.apply(limit*.994);
 fprintf(stderr,"archive %d %.7f\\n",archive.count,archive.benefit);
 fprintf(stderr,"stats''')
(d/'shared.cpp').write_text(s)

from pathlib import Path
d=Path(__file__).parent
s=(d/'connected.inc').read_text()
s=s.replace('int stride=p>root?1:-1;', 'int stride=side?-1:1;')
s=s.replace('int a=k<=2?k:3+dice(k==3?4:12);','int a=k<=2?k:3+dice(k==3?4:12);if((p-root)*stride<0&&abs(p-root)<=a)continue;')
s=s.replace(' V search(',''' int recentC[32];int poolSize=0;
 int degree=integer("WIDTH",3),gear=integer("GEAR",1);
 double floor=realvar("LOW",.07),ceiling=realvar("HIGH",.49),allow=realvar("LINK",.26),pace=realvar("PACE",1.);
 V search(''')
a=s.index('  int stagnation=0,checks=0;')
b=s.index('  if(getenv("TRACE"))fprintf(stderr,"chains',a)
s=s[:a]+'''
  int checks=0,distance=integer("DIST",6);
  double amplitude=ceiling,stepGain=realvar("RISE",.12);
  double acceptance=.04;
  int completed=0;
  while(t<stop){
   double f=(t-stop+duration)/duration;
   strict=f>.975?0:distance;
   if(!strict&&over)project(true);
   tabu=ban;
   beta=inv/unit*(cost>budget?5.:1.+max(0.,1.1-1.6*f));
   fee=threat*(.4+f*f*f*6.6);
   riskW=.000002/unit;
   if(!(checks&7))weak();
   if(!(checks&1))edgeW=.001/(max(Q+.001*g,1.)*unit);
   double target=pace*(.035*pow(.036,f));
   if(gear&&checks%4==3){
    double ratio=acceptance/target;
    amplitude=clamp(amplitude*exp(stepGain*clamp(1.-ratio,-1.,1.)),.012,.77);
   }
   if(!gear)amplitude=floor+(ceiling-floor)*(1-f)*(1-f);
   int count=0;
   double aperture=allow*(.36+1.55*f);
   for(int j=0;j<512;j+=degree){
    Action move;
    move.value=-amplitude-aperture;
    for(int r=0;r<degree;r++)propose(move);
    if(move.value>-amplitude){
     commit(move);count++;
     edgeW=.001/(max(Q+.001*g,1.)*unit);
    }else if(move.value>-amplitude-aperture&&limitDepth){
     totalTry++;
     if(grow(move,amplitude,.79*(1.-f),limitDepth)){count++;totalOK++;}
     edgeW=.001/(max(Q+.001*g,1.)*unit);
    }
   }
   inspected+=512;completed+=count;
   acceptance+=.13*(count/512.-acceptance);
   if(over&&checks%256==255)project(false);
   if(getenv("TRACE")&&!(checks%512))fprintf(stderr,"%.3f t %.5f f %.5f miss %d amp %.4f accept %.4f\\n",f,points(exact()),points(highScore),over,amplitude,acceptance);
   checks++;t=sec();
  }
''' +s[b:]
s=s.replace('  int completed=0;','').replace('completed+=count;','')
(d/'burst.inc').write_text(s)
(d/'burst.cpp').write_text((d/'flux.cpp').read_text().replace('local.inc','burst.inc'))

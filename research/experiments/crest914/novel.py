from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 int plan=atoi(envs("MODE","1"));''')
s=s.replace('     ratio*=flow.response;', '''     ratio*=flow.response;
     if(frac>.23&&frac<.94){
      double targetNov=.19*pow(1.-frac,2)+.002;
      double signedErr=clamp(log((flow.nov+.006)/(targetNov+.006)),-1.,1.);
      ratio*=exp((plan==1?.35:plan==2?-.33:plan==3?.65:.19)*signedErr);
     }''')
s=s.replace('  extension=recovery/invT;', '''  extension=recovery/invT;
  if(fraction>=origin&&plan>=3){
   if(flow.nov<.03){layers=16;extension*=1.8;}
   else layers=7;
  }''')
Path('bin/crest914/novel.cpp').write_text(s)

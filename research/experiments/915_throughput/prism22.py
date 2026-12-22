from pathlib import Path
s=Path("hyb3e.cpp").read_text()
# A successful line search leaves the accepted marginals in al and be.
s=s.replace('if(tr==8){if(!nh)break;', 'if(tr==8){eval(lam,gr);if(!nh)break;').replace('  eval(lam,gr);return err;', '  return err;')
s=s.replace('static double KMX=.3;', 'static double KMX=.3;\nstatic const int prism=atoi(envs("TUNE","1"));')
s=s.replace('gd.setBeta(20);gd.sweep(pass?3:6,12,8,.6);','''gd.setBeta(20);
  bool heavy=gd.K>=152||gd.pr.size()>N;
  if(heavy&&prism==2)return false;
  if(heavy&&prism){
   bm.resolveEvery=160;
   gd.sweep(pass?1:3,8,12,.6);
  }else gd.sweep(pass?3:6,12,8,.6);''')
s=s.replace('pass?30000:100','pass?(heavy&&prism?6000:30000):100')
s=s.replace('min(45000.,max(3000.', 'min(45000.,max(1000.')
s=s.replace('if((pass&&top>0)||elapsed()>stop)break;', 'if((pass&&top>0)||elapsed()>stop*(heavy&&prism?.64:1.))break;')
Path('prism22.cpp').write_text(s)

from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('if(tr==8){if(!nh)break;', 'if(tr==8){eval(lam,gr);if(!nh)break;').replace('  eval(lam,gr);return err;', '  return err;')
s=s.replace('static double KMX=.3;', 'static double KMX=.3;\nstatic int crest=atoi(envs("TUNE","1"));')
s=s.replace('bm.init();gd.curves(p.data());double top=-1;', '''bm.init();gd.curves(p.data());double top=-1;
 bool dense=gd.K>=160;
 if(dense&&crest==2)return false;
 if(!dense)stop*=crest==1?1.6:1.22;''')
s=s.replace('gd.sweep(pass?3:6,12,8,.6);','''if(dense){bm.resolveEvery=164;gd.sweep(pass?1:2,9,12,.6);}
  else gd.sweep(pass?3:6,12,8,.6);''')
s=s.replace('pass?30000:100','pass?(dense?6500:36000):100')
s=s.replace('min(45000.,max(3000.', 'min(47000.,max(1500.')
Path('crest22.cpp').write_text(s)

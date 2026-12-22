from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('if(tr==8){if(!nh)break;', 'if(tr==8){if(K>=160)eval(lam,gr);if(!nh)break;').replace('  eval(lam,gr);return err;', '  if(K<160)eval(lam,gr);return err;')
s=s.replace('gd.sweep(pass?3:6,12,8,.6);','''if(gd.K>=160){bm.resolveEvery=164;gd.sweep(pass?1:2,9,12,.6);}
  else gd.sweep(pass?3:6,12,8,.6);''')
s=s.replace('pass?30000:100','pass?(gd.K>=160?6500:30000):100')
s=s.replace('min(45000.,max(3000.', 'min(K>=160?47000.:45000.,max(K>=160?1500.:3000.')
Path('summit22.cpp').write_text(s)

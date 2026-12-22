from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text().replace('   if(soft&&dual.mode','''   static double snap=.25;
   if(frac>=snap){
    snap+=.10;
    fwrite(s.p.data(),4,N,stderr);
   }
   if(soft&&dual.mode''')
Path('research/experiments/v69/record.cpp').write_text(s)

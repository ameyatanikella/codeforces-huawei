from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('struct Trellis{',Path('scatter26.inc').read_text()+'\nstruct Trellis{')
s=s.replace(' const vector<int>&out=',''' double initial26=BEST_F,ts26=elapsed();
 if(N>=50&&!BEST.p.empty()){
  scal=.001+38*min(.01,BEST.invQG);
  while(elapsed()<TL-.003&&attempt26<200){
   State trial;
   scatterMode=1+attempt26%2;attempt26++;
   if(scatter26(trial,BEST)&&trial.F()>BEST_F+1e-12){
    offerBest(trial);gain26++;
   }
  }
 }
 const vector<int>&out=''')
s=s.replace(' fputs(buf.c_str(),stdout);',''' fputs(buf.c_str(),stdout);
 fprintf(stderr," trials %d improved %d delta %.11f started %.5f",attempt26,gain26,100*(exp(BEST_F)-exp(initial26))/U,ts26);''')
Path('finish26.cpp').write_text(s)

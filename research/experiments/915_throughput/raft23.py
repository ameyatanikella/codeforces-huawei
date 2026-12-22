from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('static double WARM=.5;', '''static double WARM=.5;
static const int raft=atoi(envs("TUNE","1"));''')
s=s.replace(' double reflect=.385;', ''' double reflect=.385;
 State checkpoint;
 double peakScore=-1e30,epoch=.24;
 int bill=0;
 double spike=0;''')
s=s.replace('    reflect+=.25;', '    peakScore=-1e30;reflect+=.25;')
s=s.replace('   if(soft&&frac>=adjustAt){','''   // Select within a cooling epoch, then start a new branch from its
   // best state. Penalize only actual displacement beyond the window.
   if(soft&&!WARM&&frac>=.16&&frac<.95&&!(iters&2047)){
    double val=s.F()-(price-1.)*s.cost*INV_B-pressure*win.total;
    if(val>peakScore){
     peakScore=val;checkpoint=s;bill=win.total;
    }
    if(frac>=epoch){
     epoch+=raft==1?.075:.034;
     if(peakScore-val>2./invT){
      s=checkpoint;s.p.reserve(N+16);
      win.adjust(s);tide.record(s);
      if(raft!=3)spike=.28;
     }
     peakScore=-1e30;
    }
   }
   if(soft&&frac>=adjustAt){''')
s=s.replace('exp(adj));','exp(adj+spike));spike*=.983;')
Path('raft23.cpp').write_text(s)

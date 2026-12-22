from pathlib import Path
s=Path('hyb3e.cpp').read_text()
s=s.replace('static double KMX=.3;', '''static double KMX=.3;
static int lane=atoi(envs("TUNE","0"));''')
s=s.replace('if(gd.K>(gd.pr.empty()?KMX+.2:KMX)*N)return false;', '''auto l=lo,h=hi;
 bool wide=gd.K>(gd.pr.empty()?KMX+.2:KMX)*N;
 if(wide){
  if(!lane)return false;
  // Limit the number of simultaneous jobs by centering a corridor on the legal Smith schedule.
  for(int i=0;i<N;i++){
   int v=cur.p[i];lo[v]=max(lo[v],i-lane);hi[v]=min(hi[v],i+lane);
  }
  gd.start(1/(Qsum+88.*(N-1)));p=cur.p;
  stop*=.54;
 }
 ''')
s=s.replace(' bm.hist.clear();if(top>0)WARM=warm;', ''' if(wide){lo.swap(l);hi.swap(h);warm=.23;}
 bm.hist.clear();if(top>0)WARM=warm;''')
s=s.replace('pass?30000:100','pass?(wide?5000:30000):100').replace('min(45000.,max(3000.', 'min(45000.,max(750.')
Path('lane22.cpp').write_text(s)

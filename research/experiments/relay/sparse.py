from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase9.cpp').read_text().replace('"FAN",0','"FAN",7').replace('"ALLGAP",512','"ALLGAP",256')
s=s.replace('S=5504,A=18000,B=4096,H=16384','S=10000,A=24000,B=4096,H=32768').replace(')>>50;',')>>49;')
s=s.replace('0,S-3','0,5400').replace('&&cells[q].sum==sum','').replace('&&v.sum==old.sum+x','')
s=s.replace(' U tag[M];int checkpoints',''' U mapLog[M][4096],prior[M];
 int counts[M],period=knob("STORE",256);
 double begin=knob("SPAN",.6);
 void capture(){
  U h=0;
  for(int k=0;k<n;k++){
   h^=tag[route.id[k]];
   if(prior[k]!=h){
    prior[k]=h;mapLog[k][counts[k]++&4095]=h;
   }
  }
 }
 U tag[M];int checkpoints''')
s=s.replace('   int target=0;','''   int target=0;
   if(!length&&period)for(int j=0;j<min(4096,counts[k-1]);j++)to.get(mapLog[k-1][j],0);''')
s=s.replace('  library.push(f);','''  if(library.period&&f>=library.begin&&!(iterations&(library.period-1)))library.capture();
  library.push(f);''')
s=s.replace(' menu.sample();menu.pack();',' library.init();menu.sample();menu.pack();')
s=s.replace('budget*.97,elapsed()+budget*.068','budget*.979,elapsed()+budget*.105')
s=s.replace('"WALK",.88','"WALK",.857')
(d/'phase10.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)

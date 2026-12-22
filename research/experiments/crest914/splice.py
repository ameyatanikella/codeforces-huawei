from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static int nextK,stepK;', '''static int nextK,stepK;
static int repairMode;
static RNG links(978631);''')
a=s.index('  int trials=span?')
b=s.index('    if(k==a||k==b)',a)
s=s[:a]+'''  // A repair can join either exposed endpoint, or pull out a run
  // adjacent to the hole. Sample both ends without repeating short cuts.
  int a0=u,b0=v;uint32_t old=junction[u][v];unsigned toss=links.next();
  int trials=span?(repairMode==2?16:12):0;
  for(int t=0;t<trials;t++){
   int i=g,j=g;
   bool right=t&1;
   int count=right?nr[v]:PREFN[u];
   if(!count)continue;
   int rank=t>>1;
   if(rank>=4)rank=(toss>>((t-8)*4)&15)%min(count,14);
   if(rank>=count)continue;
   if(right)i=s.pos[invQ[v][rank]]+1;
   else j=s.pos[PREF[u*24+rank]&65535];
   if(i==j||i==j+1)continue;
   int a=min(i,j),b=max(i,j);
   int xi=i==g?a0:s.p[i-1],yi=i==g?b0:i==N?N:s.p[i],xj=j==g?a0:j?s.p[j-1]:N,yj=j==g?b0:s.p[j];
   uint32_t one=junction[xi][yj],two=old+(i==g?junction[xj][yj]:junction[xi][yi]);
   ll po=s.PO[i],pp=s.PP[i],O2=s.PO[j]-po,P2=s.PP[j]-pp;
   int reps=t<4?6:4;
   for(int side=0;side<reps;side++){
    bool dir=side&1;
    int gap=1;
    if(side>=2){
     int run=dir?coalFwd[yj]:coalBwd[xi];
     gap=side<4?(run>1?run:2):2+int(toss>>(t*4+dir*3)&7);
     if(side>=4&&gap==max(run,2))continue;
    }
    int k=dir?j+gap:i-gap;
    if(k<0||k>N||(i>j&&(k<=a||k>=b)))continue;
''' +s[b:]
s=s.replace(' scan=2;term=.6;', ' repairMode=atoi(envs("MODE","1"));scan=2;term=.6;')
s=s.replace('   if(gain>0){','''   if(gain>0){''')
s=s.replace('   if(gain<=bound)continue;\n   // Equal', '   if(gain<=bound)continue;\n   // Equal')
s=s.replace('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,weightR*opt);
    if(repairMode==3)gain+=scal*.14*(double(links.next()>>48)/65536.-.5);''')
s=s.replace(' nextK=30;stepK=5;', ' nextK=30;stepK=5;if(repairMode==3)layers=12,recovery=3.4;')
Path('bin/crest914/splice.cpp').write_text(s)

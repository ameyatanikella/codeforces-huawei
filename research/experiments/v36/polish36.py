"""Remove development-only branches, counters and array capacity left over from wider beams."""
def polish36():
 global s
 rep('Multi-Agent Collaboration Routing v27b.', 'Multi-Agent Collaboration Routing v36.')
 if 'static float odds' in s:
  cut(',heatChoice=0;', 'static void rerank', ';\n')
  cut('  if(style==1)fresh', '  value=(1.-blend)')
  cut(' if(heatChoice>0&&count){','static double initialExtraPrice','}\n')
  cut(' if(heatChoice>0&&cs&&odds',' for(int i=0;i<32;++i){\n  int h=slotsQ')
  rep('static double blend=','static const double blend=')
  rep('static double drop=','static const double drop=')
 rep('multiK,nShift,rough;', 'multiK,nShift;')
 rep('multiK=4;rough=0;nShift=GAP;', 'multiK=4;nShift=GAP;')
 rep('if(!rough)break;', 'break;')
 rep('layers=7;origin=.62;recovery=','layers=7;recovery=')
 rep(',last[505],live[505];',',last[505];')
 if 'struct Trellis' in s:
  rep(',n=0,miss=0;',',n=0;')
  rep(',follow=0;', ';')
  rep(' ll cells=0,links=0,steps=0;', '')
  rep('    cells++;', '')
  rep('     ++steps;', '')
  rep('     if(q>=K){++miss;continue;}', '     if(q>=K)continue;')
  rep('     ++q;links++;','     ++q;')
  rep('// Feedback is based on how many successors actually changed within each\n// 8192-step batch as well as the number of accepted proposals.', '// Track connections that persist across evenly spaced snapshots.')
  add('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','''// Collect order ideals during a single walk. Measure both accepted
// transitions and the number of distinct changed successors per batch.''')
 if 'struct Band' in s:
  rep('H=1<<16,W=2048,K=24;', 'H=1<<16,W=1024,K=24;')
  rep('len,idx,deadline;', 'len,deadline;')
  rep('double value,rank;', 'double value;')
  rep('short job,groups;bool operator<(const Ed&x)const{return f>x.f;}', 'short job;')
  rep('prefix(m),prefix(m),0,m,0,0,0','prefix(m),prefix(m),0,m,0,0')
  rep('pool[e]={d,fit,h,j,(short)i,(short)g};','pool[e]={d,fit,h,j,(short)i};')
  rep('cap=6,group=1;', 'cap=6;')
  rep(' int dr=2,kind=0,shrink=1;', '')
  rep('dr==2?rng.range(2):dr,stop','rng.range(2),stop')
  rep('tilt=.25,future=0,sub=0,','')
  rep(' int shape=0;', '')
  rep(' double freeze=.8,wobble=', ' double wobble=')
  rep(',portion=.42,chance=', ',chance=')
  rep(' int style=0,maxRun=7;', '')
  rep('ll length=0,objects=0,spans=0;', '')
  rep('length+=n;objects+=n;spans++;', '')
  rep('  length+=right-left;objects+=n;spans++;','')
  rep('own[505],by[M],dueOrder', 'own[505],dueOrder')
  rep(' ll calls=0,visits=0,checked=0,joined=0,won=0;','')
  rep('     checked++;', '')
  rep('value[i][k+1];joined++;','value[i][k+1];')
  rep('   visits+=n;','')
  rep('  calls++;','')
  rep('offerBest(s),won++;','offerBest(s);')
  if 'int scheme=1' in s:
   rep('int scheme=1,tries=5,land=2;', 'int tries=5,land=2;')
   rep('  if(scheme)for(int r=0;r<tries;r++){','  for(int r=0;r<tries;r++){')
   rep('  if(scheme==4)count=1;', '')
   rep('  for(int i=2;i<count;i++)center[i]=rng.range(N);','')
   rep('int ranking[505],center[16];','int ranking[505],center[2];')
   rep('double near=scheme==2?max(0.,z):scheme==3?0.:z;', 'double near=z;')
  # The number of possible heads is at most the cap of 6 runs.
  # A union adds at most K preferred jobs and one neighboring candidate.
  s=s.replace('W*(K+M/2+3)','W*(K+8)')
  rep('int bin=clamp(84+int((fit-low)*bins),0,255);','int bin=84+int(clamp((fit-low)*bins,-84.,171.));')
  add('     double d=t.value+value[v][i]-C*inv;', '''     // A return to the reference suffix completes a legal candidate
     // even if this label would miss the next beam cutoff.''')
  add('   int cap=width,minbin=255;', '''   // Reduce the label set by approximate score quantiles. Bounds and
   // hash matches affect pruning only. Replay the actual cut sequence.''')
 assert not re.search('stderr|argv|abort\\(|ARCHIVE|PAST|BINARY|\\bGRID\\b',s)
 assert set(re.findall(r'(?:getenv|envs)\("([^"]+)"',s))=={'ROUTE_TL','ROUTE_RNG'}
 s='\n'.join(l.rstrip()for l in s.splitlines())+'\n'
 s=re.sub(r'\n\n\n+', '\n\n',s)

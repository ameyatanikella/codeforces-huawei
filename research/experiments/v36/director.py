if not globals().get('useMentor',False):exec(open("preferences.py").read())
else:exec(open("mentor.py").read())
add('struct Band{',inc("fragility"))
A=[','.join(v.split())for v in Path('fragility_weights.txt').read_text().splitlines()]
assert len(A)==8
add(' pair<int,int> select(const State&s,RNG&rng){', ''' double precision[8][26]={\n'''+',\n'.join('{'+w+'}' for w in A)+'''};
 bool initModel=false;
 double smooth=atof(envs("SMOOTH",".26")),rho0=atof(envs("CORR",".52")),horizon=atof(envs("BREADTH","1.0")),epsilon=atof(envs("JITTER",".14"));
 int via=atoi(envs("VIA","8")),model=atoi(envs("MODEL","3"));
 double prob=atof(envs("EXPOSE",".66"));
''')
add('  int count=min(land,(n+10)/11);','''  if(!initModel)fault.prepare(s),initModel=true;''')
add('   ranking[i-1]=i;','''   fault.build(s,i);
   double z=0;
   for(int j=0;j<26;j++)z+=precision[model][j]*fault.arr[i][j];
   cash[i]=(1.-prob)*cash[i]-smooth*z;''')
rep('  if(scheme)for(int r=0;r<tries;r++){','  if(scheme)for(int r=0;r<tries+via;r++){')
rep('   int u=preferred[a][rng.range(num)];','''   int u=r<tries?preferred[a][rng.range(num)]:fault.observed[rng.range(128)][a];
   if(u==N)continue;''')
rep('   val[i]=near+breadth*cash[i]-fuzz*shock[rng.next()&65535];','''   double cov=0;
   for(int j=0;j<count;j++)if(center[j])cov=max(cov,fault.corr(i,center[j]));
   val[i]=near+horizon*cash[i]-rho0*cov-epsilon*fuzz*10*shock[rng.next()&65535];''')
rep('  int scheme=1,tries=5,land=2;', '  int scheme=1,tries=5,land=2;') if '  int scheme=1,tries=5,land=2;' in s else None
rep(' int scheme=1,tries=5,land=2;',' int scheme=1,tries=5,land=atoi(envs("CENTERS","2"));')

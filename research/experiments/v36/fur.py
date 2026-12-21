exec(open('dual.py').read())
add(' int generation=0,tab[H]', ''' Mask okslot[M],bestQ[M],goodQ[M],fairQ[M],weakQ[M];
 double extraQ[M][M];
 int modeF=atoi(envs("MODE","1"));
 double scaleF=atof(envs("MIX",".68")),lookF=atof(envs("SEE",".63")),closeF=atof(envs("CLOSE",".065")),recheck=atof(envs("RECHECK","2"));
 double shape0=atof(envs("SHAP",".04")),hold=atof(envs("HOLD","-.076")),keep=atof(envs("KEEP",".10")),preserve=atof(envs("KEEP0",".105")),drag=atof(envs("DRAG",".006"));''')
add('  Line*x=front,*y=after;', '''  for(int i=0;i<m;i++){
   Mask b={},g={},f={},e={},a={};
   for(int j=0;j<m;j++){
    auto&job0=job[j];
    double q=value[i][j]-unit*.004*abs(j-i-1);
    if(q>=-.04*unit)b.mark(j);
    if(q>=-.22*unit)g.mark(j);
    if(q>=-.45*unit)f.mark(j);
    if(q>=-.72*unit)e.mark(j);
    double z=(job0.o*(pp[j]-pp[i])-job0.p*(po[j]-po[i]))*INV_B;
    extraQ[i][j]=j>i?clamp(z,-.4*unit,1.5*unit):0;
    if(job0.early<=i&&job0.late>=i&&(j<=i||z<.55*unit))a.mark(j);
   }
   okslot[i]=a;bestQ[i]=b;goodQ[i]=g;fairQ[i]=f;weakQ[i]=e;
  }
''')
add('   n=min(num,width);\n   if(num>n)nth_element(pool,pool+n,pool+num);',inc('future'))
rep('envs("TOLL",".19")','envs("TOLL",".12")')
rep('envs("JITTER",".055")','envs("JITTER",".04")')

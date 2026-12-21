exec(open('slim.py').read())
add(' for(;;iters++){',''' const int district=atoi(envs("TILE","32")),place=atoi(envs("WHERE","0")),style=atoi(envs("STYLE","0"));
 const int chunks=(N+district-1)/district;
 const double kappa=atof(envs("KP",".07")),wide=atof(envs("CLAMP",".52")),mass=atof(envs("FREQ",".25")),t0=atof(envs("ON",".04")),t1=atof(envs("OFF",".94")),inertia=atof(envs("PULL",".04"));
 int group[505];double nowT[505],drift[505]={},heatup[505]={};
 for(int i=0;i<N;++i)group[i]=i*chunks/N,nowT[i]=1.;
 double variable=1.,amp=0;
 ll bursts=0;''')
rep('    int changes=0;\n    for(int i=0;i<N;i++){','''    int changes=0;
    int fires[505]={};
    for(int i=0;i<N;i++){''')
rep('changes+=h!=v;h=v;', 'fires[group[i]]+=h!=v;changes+=h!=v;h=v;')
add('    double ratio=changes/(goal+.02);','''    if(shortlist&&frac>=t0&&frac<t1){
     double avg=0;
     for(int i=0;i<chunks;i++){
      double ref=style==2?changes:goal;
      drift[i]+=(min(6.,(chunks*fires[i]+.1)/(ref+.1))-drift[i])*mass;
      double swing=-log(.15+drift[i]);
      if(style==1)swing=1.-drift[i];
      double z=heatup[i]=clamp((1-inertia)*heatup[i]+kappa*clamp(swing,-1.8,1.6),-wide,wide);
      avg+=z/chunks;
     }
     for(int i=0;i<chunks;i++){
      double z=heatup[i]=clamp(heatup[i]-avg,-wide,wide);
      amp+=abs(z)/chunks;nowT[i]=exp(z);
     }
     ++bursts;
    }else fill_n(nowT,chunks,1.);''')
rep('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '''   int u=group[m.a],v=group[m.c];
   variable=place==0?nowT[group[m.b?m.b:m.c]]:place==1?.5*(nowT[u]+nowT[v]):place==2?min(nowT[u],nowT[v]):max(nowT[u],nowT[v]);
   double coin=(carry>=0?carry:coins[rng.next()&4095]/invT)*variable;
   extension*=variable;''')
rep(' BADN=0;\n}', ' if(bursts)fprintf(stderr,"TEMP %.6f\\n",amp/bursts);\n BADN=0;\n}')

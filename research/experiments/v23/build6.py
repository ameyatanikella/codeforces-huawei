from pathlib import Path
exec(Path('build5.py').read_text().split("\nPath('lab.cpp')")[0])
insert(' const bool adapt=', ''' const double live=atof(envs("LIVE","1")),kept=atof(envs("KEEP","1.2")),rho=atof(envs("RHO",".27")),lambda=atof(envs("STEP",".05"));
 double ema=-1;
 int hist[505];long totals[6]={},progress[6]={},epoch[6]={};
 for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);''')
replace_section('    double step=clamp(0.055','    adj=clamp', '''    int changes=0;
    for(int i=0;i<N;i++){
     int &h=hist[s.p[i]],v=s.at(i+1);changes+=h!=v;h=v;
    }
    int ix=min(5,int(frac*6));totals[ix]+=accepted-last;progress[ix]+=changes;epoch[ix]++;
    double goal=N*(1-exp(-kept*target*8192/N));
    double ratio=changes/(goal+.02);
    if(ema<0)ema=ratio;
    ema+=(ratio-ema)*rho;
    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);
''')
rep(' BADN=0;\n}', ''' if(getenv("LOG")&&mainPass)for(int i=0;i<6;i++)fprintf(stderr,"%ld/%ld/%ld ",totals[i],progress[i],epoch[i]);
 BADN=0;
}''')
s=s.replace('envs("EXTRA","1")','envs("EXTRA",".68")').replace('envs("FQ","11")','envs("FQ","13")').replace('envs("SCAN","3")','envs("SCAN","2")')
Path('lab.cpp').write_text(s)

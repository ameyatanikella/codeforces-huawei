exec(open("b10.py").read().rsplit('put("lab.cpp")',1)[0])
rep(' double ema=-1;', ''' double ema=-1,lagEMA=-1;
 int older[505];
 const double influence=atof(envs("MIX",".42")),slowK=atof(envs("DECAY",".64")),intensity=atof(envs("GAIN","1"));''')
rep('for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);','for(int i=0;i<N;i++)older[s.p[i]]=hist[s.p[i]]=s.at(i+1);')
rep('    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);', '''    if(!(iters&65535)){
     int distinct=0;
     for(int k=0;k<N;k++){
      int &val=older[s.p[k]],n=s.at(k+1);
      distinct+=n!=val;val=n;
     }
     double aim=N*(1-exp(-slowK*kept*target*65536/N));
     lagEMA=distinct/(aim+.02);
    }
    double observed=live*ema+(1-live)*rate/(target+1e-6);
    if(lagEMA>=0&&frac>.24)observed=pow(max(.02,observed),1-influence)*pow(max(.02,lagEMA),influence);
    double step=clamp(-lambda*intensity*log(.025+observed),-.06,.06);''')
s=s.replace('"NEW","4"','"NEW","3"').replace('"SPAN","2"','"SPAN","1"').replace('"FROM","20"','"FROM","30"')
put("lab.cpp")

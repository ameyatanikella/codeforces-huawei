rep(' double fraction=0;', ''' const double when=atof(envs("WHEN",".43")),amp=atof(envs("AMP","1.3"));
 const int pulses=atoi(envs("PULSES","6")),modeP=atoi(envs("TYPE","1"));
 double pulse=0;
 int epoch=-1;
 double fraction=0;''')
rep('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   if(soft&&frac>when&&frac<stopsoft){
    double f=(frac-when)*pulses/(stopsoft-when);
    pulse=f-int(f);
    if(int(f)!=epoch){
     // At a transition reset the control integral and reopen motion.
     // A feasible checkpoint can replace a stale or infeasible order.
     if(epoch>=0&&(modeP&1)&&!BEST.p.empty()){
      s=BEST;
      win.total=0;
      win.init(s);
      feasibleSamples=0;
      for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
     }
     epoch=int(f);
    }
   }else pulse=.5;''')
rep('    adj=clamp(adj+step,-1.8,1.0);','''    adj=clamp(adj+(epoch<0?step:step*.14),-1.8,1.0);''')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   double burst=epoch<0?0:amp*(.4-pulse);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj+burst));
   if(modeP&2)pressure*=exp(-burst*1.5);''')

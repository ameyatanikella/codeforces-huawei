exec(open('base.py').read())
pre(' double ema=-1;', ''' int oldpos[505];double emaM=-1,anchor=0.;
 const double mixM=atof(envs("MIX",".35")),spanM=atof(envs("SPAN",".06")),decayM=atof(envs("DEC","1")),offsetM=atof(envs("SHIFT","1"));''')
rep('for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);','for(int i=0;i<N;i++)oldpos[s.p[i]]=i,hist[s.p[i]]=s.at(i+1);')
pre('    int changes=0;', '    int movement=0,cap=max(1,int(spanM*N));')
pre('     int &h=hist[s.p[i]],v=s.at(i+1);changes+=h!=v;h=v;', '     int &p=oldpos[s.p[i]];movement+=min(cap,abs(p-i));p=i;')
rep('    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);','''    double distance=double(movement)/max(1.,cap*goal);
    if(frac<.21){
     if(frac>.08)anchor+=.06*(distance-anchor);
    }
    double metric=live*ema+(1-live)*rate/(target+1e-6);
    if(frac>=.21&&anchor>.001&&mainPass&&shortlist){
     double motion=distance/(offsetM*anchor*pow(decayM,frac-.21));
     if(emaM<0)emaM=motion;
     emaM+=rho*(motion-emaM);
     metric+=mixM*(emaM-metric);
    }
    double step=clamp(-lambda*log(.025+metric),-.06,.06);''')
put()

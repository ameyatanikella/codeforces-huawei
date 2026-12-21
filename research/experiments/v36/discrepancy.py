exec(open("preferences.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',''' struct Option{double raw,fit,pen;unsigned tag;short job,g;};
 double trade=atof(envs("RANK",".099")),memory=atof(envs("MEM",".85")),ignore=atof(envs("SLACK",".036"));
 int disc=atoi(envs("DISC","0"));
 double inherited[W*(K+M/2+3)];
''')
add('    while(choices){','''    Option pending[M];int batch=0;
    double mx=-1e20,second=-1e20,third=-1e20;''')
rep('     unsigned h=t.hash^key[i];int b=(h+key[i]*13585u)>>16;', '     unsigned h=t.hash^key[i];')
rep('     fit+=pref;','''     fit+=pref;
     double loc=fit-noise0[0]*(disc==4);
     if(loc>=mx)third=second,second=mx,mx=loc;
     else if(loc>=second)third=second,second=loc;
     else third=max(third,loc);
     pending[batch++]={d,fit,loc,h,short(i),short(g)};
    }
    for(int h0=0;h0<batch;h0++){
     Option&e0=pending[h0];double d=e0.raw,fit=e0.fit;
     unsigned h=e0.tag;int b=(h+key[e0.job]*13585u)>>16;
     int i=e0.job,g=e0.g;
     double dz=max(0.,mx-e0.pen-ignore);
     if(disc==0)dz=dz>0.;
     else if(disc==1)dz=double(dz>0.)+double(e0.pen+ignore<second)+double(e0.pen+ignore<third);
     else if(disc==2)dz=min(4.,dz*4.);
     else if(disc==3)dz=dz>0.?1.:min(1.,5.*(mx-second))-.5;
     else if(disc==5)dz=min(dz,4.);
     double credit=t.rank*memory+trade*dz;fit-=credit;''')
rep('     counts[bin]++;cutbin[e]=bin;', '     inherited[e]=credit;counts[bin]++;cutbin[e]=bin;')
rep('t.value=c.raw;','t.value=c.raw;t.rank=inherited[a];')

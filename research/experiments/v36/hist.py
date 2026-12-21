exec(open('rapid.py').read())
add(' int generation=0,tab[H]', ''' int cutbin[W*(K+M/2+3)];
 double margin=atof(envs("MARGIN",".25")),bins=atof(envs("BINS","85"));
 int shape=atoi(envs("SHAPE","0"));
 double noise0[4096];''')
rep('int n=1,best=-1,ix=0;double high=1.e-12;', 'int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;')
rep('  for(int k=0;k<m&&n;k++){','''  double inv=INV_B/unit;ev/=unit;eta/=unit;
  for(int i=0;i<4096;i++)noise0[i]=eta*shock[rng.next()&65535];
  for(int k=0;k<m&&n;k++){''')
rep('    double delta=value[i][j]=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];', '''    double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;''')
rep('   int num=0;generation++;','   int num=0;generation++;int counts[256]={};double floor=low-margin;')
rep('    int gaps=heads.count();','    int gaps=heads.count();')
cut('     double d=t.value+value[v][i]-C*INV_B;','   swap(x,y);', '''     double d=t.value+value[v][i]-C*inv;
     Mask tail=a;tail.del(i);
     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];joined++;
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }
     unsigned h=t.hash^key[i];int b=(h+key[i]*13585u)>>16;
     double fit=d-ev*g+noise0[rng.next()&4095];
     if(fit<floor&&n>width/2&&h!=0)continue;
     int e;
     if(tab[b]==generation&&pool[loc[b]].code==h&&pool[loc[b]].job==i){
      e=loc[b];
      if(d<=pool[e].raw)continue;
      counts[cutbin[e]]--;
     }else tab[b]=generation,loc[b]=e=num++;
     int bin=clamp(84+int((fit-low)*bins),0,255);
     counts[bin]++;cutbin[e]=bin;
     pool[e]={d,fit,h,j,(short)i,(short)g};
    }
   }
   visits+=n;
   int cap=width,minbin=255;
   while(minbin>0&&cap>counts[minbin])cap-=counts[minbin--];
   if(num>=width)low+=(minbin-84)/bins;else low=max(-2.5,low-.2);
   n=0;
   for(int a=0;a<num&&n<width;a++){
    int b=cutbin[a];if(b<minbin||(b==minbin&&--cap<0))continue;
    int j=n++;auto&c=pool[a];int i=c.job;auto&z=job[i];auto&t=y[j];t=x[c.src];
    route[k][j]={(short)c.src,(short)i};t.value=c.raw;
    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
   }
''')
rep('int ids[M];for(int k=best;k>=0;k--)', 'int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--)')

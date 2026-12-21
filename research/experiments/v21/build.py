from pathlib import Path
exec(Path('r10.py').read_text().split("\nPath('lab.cpp')")[0])
insert(' const int local=atoi','''const int feeds=atoi(envs("FEEDS","0")),churn=atoi(envs("CHURN","0")),inv=atoi(envs("INV","0")),per=atoi(envs("PER","262144"));
 double fb=0;
 int nfb=0;''')
rep('      recent.save(peak);','''      if(mainPass&&feeds&&frac>.26&&(iters&(per-1))==0&&!BEST.p.empty()){
       double h=BEST_F;
       State temp=BEST;
       twin(temp,peak,(iters/per)&1,deadline,58,1);
       if(feeds&4)twin(temp,s,!((iters/per)&1),deadline,58,1);
       fb+=BEST_F-h;
       if(BEST_F>h)++nfb;
       if((feeds&1)&&BEST_F>h)peak=BEST;
       if((feeds&2)&&frac>.54&&BEST_F>h+1e-5){
        s=BEST;
        if(soft){win.total=0;win.init(s);}
       }
      }
      recent.save(peak);''')
rep(' if(getenv("LOG"))fprintf(stderr," it%ld',' if(getenv("LOG"))fprintf(stderr," fb%.6f/%d",fb,nfb);\n if(getenv("LOG"))fprintf(stderr," it%ld')
rep('refreshBad(s);','''refreshBad(s);
    if(churn){
     int k=0;for(int i=0;i<N-1;i++){
      int u=s.p[i],v=s.p[i+1];
      if(recent.count>=4&&recent.next[u][rng.range(recent.count)]!=v)BADA[k++]=u;
     }
     if(k)BADN=k;else refreshBad(s);
    }''')
rep('    if(mainPass)price=1.0+', '''    if(inv&&mainPass&&(iters&65535)==0&&recent.count>=4){
     int x=rng.range(recent.count);
     recent.save(BEST.p.empty()?s:BEST);
     if(inv>1)recent.slot=x;
    }
    if(mainPass)price=1.0+''')
s=s.replace('envs("BAND","64")','envs("BAND","54")').replace('envs("CUT",".884")','envs("CUT",".910")')
Path('lab.cpp').write_text(s)

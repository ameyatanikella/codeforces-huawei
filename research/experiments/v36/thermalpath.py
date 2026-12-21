exec(open("adjusted.py").read())
add(' auto closeWindows=[&](){',''' long routeCt=0;double hiEnergy=-1.e3,load=0.;''')
add('    double rate=(accepted-last)/8192.0;', '''    if(mainPass&&shortlist){
     if((iters&16383)==0){
      double f=s.F(),st=scale,speed=1./(invT*scale);
      fprintf(stderr,"EPOCH %ld %.6f %.6f %.6f %.5f %.5f %.5f %.6f %d %lld %lld %lld %ld\\n",iters,frac,speed,f/st,BEST_F/st,s.cost*INV_B/st,s.E*.002/st,pressure/scale,win.total,ci,cc,hit,accepted);
      auto f=getenv("EVOLVE");if(f){
       static FILE*p=fopen(f,"wb");int16_t a[505];copy_n(s.p.data(),N,a);fwrite(a,sizeof(*a),N,p);
      }
     }
    }'''.replace("auto f=getenv","auto file=getenv").replace("if(f){","if(file){").replace('fopen(f,','fopen(file,'))
rep(' long routeCt=0;double hiEnergy=-1.e3,load=0.;','')

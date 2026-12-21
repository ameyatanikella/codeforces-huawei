exec(open("base.py").read())
s=Path("release.cpp").read_text()
pre("static State stash[64];",Path('weave.inc').read_text())
pre(' const double lose=2.4;', ''' const int strideW=atoi(envs("STEP","32768")),capW=atoi(envs("CAP","8")),choice=atoi(envs("CHOICE","0"));
 const double intro=atof(envs("AT",".56"));long attemptsW=0,okW=0;
 State lastW=s;''')
pre('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if(mainPass&&frac>intro&&iters%strideW==0&&!BEST.p.empty()){
     ++attemptsW;
     if(choice==2||choice==1){
      if(weave(BEST,s,capW,deadline))okW++;
     }
     if(choice!=2&&!win.total&&s.cost<=B){
      State v=s;
      int success=weave(s,choice==3?BEST:lastW,capW,deadline);
      if(success){++okW;win.init(s);}
      lastW=std::move(v);
     }else if(choice==0||choice==1)lastW=s;
    }''')
pre(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",okW,attemptsW);')
put("lab.cpp")

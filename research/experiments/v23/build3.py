from pathlib import Path
exec(Path("build1.py").read_text().split("rep('static void polish")[0])
rep('static void anneal(','''struct Replica{
 State s;
 WindowPenalty window;
 double adj=0;
 int64_t accepted=0,last=0;
 double control=1.;
 int feasibleSamples=0;
};
static void anneal(''')
rep(' double pressure=0.0,price=1.0;', ''' double pressure=0.0,price=1.0;
 int count=mainPass&&shortlist?atoi(envs("REP","3")):1,block=atoi(envs("BLOCK","8192"));
 double split=atof(envs("SPLIT",".30")),join=atof(envs("JOIN",".92")),spread=atof(envs("SPREAD",".28")),push=atof(envs("PUSH","0")),weight=atof(envs("WEIGHT",".08"));
 Replica pop[6];
 int active=0;bool multiple=false;
 long races=0,swaps=0;
 auto save=[&](){
  auto&x=pop[active];x.s=s;x.window=win;x.adj=adj;x.accepted=accepted;x.last=last;x.control=control;x.feasibleSamples=feasibleSamples;
 };
 auto load=[&](){
  auto&x=pop[active];s=x.s;win=x.window;adj=x.adj;accepted=x.accepted;last=x.last;control=x.control;feasibleSamples=x.feasibleSamples;
 };
 auto merit=[&](const Replica&x){return x.s.F()-price*0.0-pressure*x.window.total-(price-1)*double(x.s.cost)*INV_B;};''')
rep('  fill_n(win.multiplier,N,4);','  fill_n(win.multiplier,N,4);')
rep('   double frac=(t-start)*invDur;', '''   double frac=(t-start)*invDur;
   if(count>1&&frac>split&&(iters&(block-1))==0){
    save();
    if(!multiple){for(int k=1;k<count;k++)pop[k]=pop[0];multiple=true;}
    else if(active==count-1){
     races++;
     int best=0,worst=0;
     for(int j=1;j<count;j++){
      if(merit(pop[j])>merit(pop[best]))best=j;
      if(merit(pop[j])<merit(pop[worst]))worst=j;
     }
     if(frac>=join||frac>.845){
      active=best;load();count=1;multiple=false;
     }else if(rng.uni()<push){
      pop[worst]=pop[best];swaps++;
     }else{
      int j=rng.range(count-1);
      double d=(merit(pop[j+1])-merit(pop[j]))*invT*spread;
      if(d>=0||rng.uni()<fastAccept(d)){
       swap(pop[j].s,pop[j+1].s);swap(pop[j].window,pop[j+1].window);swaps++;
      }
     }
    }
    if(multiple){active=(active+1)%count;load();}
   }''')
rep('    adj=clamp(adj+step,-1.8,1.0);','    adj=clamp(adj+step*(multiple?.45:1.),-1.8,1.0);')
rep('    last=accepted;', '    last=accepted;')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj+(multiple?(active-.5*(count-1))*spread:0.)));')
rep('  double d=deltaF(s,m,1,price);','''  double d=deltaF(s,m,1,price);
  if(multiple&&weight&&m.type==0){
   const auto&f=pop[(active+1)%count].s;
   auto fit=[&](int a,int b){return a>=0&&b>=0&&f.pos[b]==f.pos[a]+1;};
   int a=s.at(m.a-1),b=s.p[m.b-1],c=s.p[m.c],A=s.p[m.a],D=s.p[m.b],C=s.at(m.c+1);
   d+=weight*scale*(fit(a,D)+fit(b,C)+fit(c,A)-fit(a,A)-fit(b,D)-fit(c,C));
  }''')
rep(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld %ld",races,swaps);\n BADN=0;\n}')
rep(' const bool adapt=', ' const bool adapt=')
Path('lab.cpp').write_text(s)

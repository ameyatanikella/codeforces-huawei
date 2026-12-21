def pulse():
    rep(" const int mode=1,width=4,bias=6;"," int mode=1;const int width=4,bias=6;")
    rep(" const int chance=8, GRate=256;"," int chance=8,GRate=256;")
    rep(" const int fq=15-mode;"," int fq=15-mode;")
    rep(" const double grantW=0.76,startCredit=origin+.01,gateW=1,radiusW=1.5;", " const double grantW=0.76,gateW=1,radiusW=1.5;")
    rep("fraction>=startCredit","fraction>=origin+.01")
    rep(" const double lose=2.52;"," double creditPulse=1.,tempPulse=1.,tokenPulse=1.;const double lose=2.52;")
    rep("double grant=coin*(lose+fraction*fraction*ramp);","double grant=creditPulse*coin*(lose+fraction*fraction*ramp);")
    rep("if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);","if(mainPass)price=tokenPulse*(1.0+initprice*extra*max(0.0,1.0-frac/pEnd));")
    rep("   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));", "   invT=1.0/(tempPulse*T0*pow(Tend/T0,frac)*exp(adj));")
    rep("static int oldP=2,GAP=6,coalP=3;","static int oldP=2,GAP=6,coalP=3,badPulse=1;")
    rep("else if((r&3)==0&&BADN)", "else if(int(r&3)<badPulse&&BADN)")
    rep("else if(!(a&3)&&BADN)", "else if(int(a&3)<badPulse&&BADN)")
    add(" for(;;iters++){", """ RNG trialRNG(3492273778829ULL^uint64_t(B)^uint64_t(atoi(envs("STRAND","20131"))));
 for(int k=0;k<N;++k){trialRNG.s+=O[k]+(uint64_t(PIN[k])<<32);trialRNG.next();}
 int enabled=atoi(envs("ALLOW","1")),stridePulse=atoi(envs("BLOCK","32768"));
 static uint64_t oldLinks[505][8];
 int observedLink[505];
 fill_n(observedLink,N,-1);""")
    add("   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);",r'''   if(mainPass&&shortlist&&!(iters&(stridePulse-1))){
    unsigned u=trialRNG.next()>>52;
    int nov=0,move=0;
    for(int k=0;k<N;k++){
     int a=s.p[k],b=k==N-1?N:s.p[k+1];
     uint64_t &word=oldLinks[a][b>>6],bit=1ULL<<(b&63);
     move+=observedLink[a]!=b;observedLink[a]=b;
     nov+=!(word&bit);word|=bit;
    }
    fprintf(stderr,"PULSE %ld %u %.7g %.8g %.9g %.11g %.11g %.11g %ld %lld %lld %d %d %d %.8g %.10g %.11g\n",
      iters,u,frac,double(clock())/CLOCKS_PER_SEC,scale,logq(s.G),-s.cost*INV_B,-.002*s.E,
      accepted,cc,hit,move,nov,win.total,1./(invT*scale),pressure/scale,BEST_F);
    if(enabled){
     oldP=(u&1)?7:1;
     chance=(u&2)?15:1;
     mode=(u&4)?2:0;fq=15-mode;
     activeP=(u&8)?8:0;
     coalP=(u&16)?8:2;
     GRate=(u&32)?128:8192;
     creditPulse=(u&64)?1.25:.75;
     origin=(u&128)?.18:.469;
     badPulse=(u&256)?2:0;
     tokenPulse=(u&512)?1.18:.82;
     tempPulse=(u&1024)?1.12:.89;
     // 2048 is a placebo.
    }
   }''')
    # Isolate changes of opportunity from shifts in the price and the temperature.
    rep("     tokenPulse=(u&512)?", "     tokenPulse=(enabled==2)?1.:(u&512)?")
    rep("     tempPulse=(u&1024)?", "     tempPulse=(enabled==2)?1.:(u&1024)?")

exec(open("glued.py").read())
exec(open("twins0.py").read())
add('static inline bool quick','''static int oldP=2,GAP=6,coalP=3;
static int level(int i,int a,int b,int c){
 static const char* g=envs("GRID","11111111111111111111111111111");
 return g[i]=='0'?a:g[i]=='2'?c:b;
}
static double set0(int i,double a,double b,double c){return level(i,0,1,2)==0?a:level(i,0,1,2)==2?c:b;}
''')
rep(' rare=10;activeP=2;', ' rare=level(1,8,12,16);activeP=level(0,2,7,12);oldP=level(16,1,2,3);GAP=level(17,4,6,9);coalP=level(18,1,3,5);')
rep('const double factor=1.25,initprice=.58;', 'const double factor=set0(2,.91,1.46,2.12),initprice=set0(4,0,.55,1.12),pEnd=set0(5,.44,.7142857,.92);')
rep('const double cooldown=1,stopsoft=.955,CH=.12;', 'const double cooldown=1,stopsoft=set0(9,.892,.955,.989),CH=set0(10,.03,.12,.32),fade=set0(3,.016,.03,.057);')
rep(' const double live=.62,kept=1.4,rho=.27,lambda=.05;', ' const double live=set0(15,.37,.62,.86),kept=1.4,rho=.27,lambda=.05;')
rep('const int mode=2,width=4,bias=6;', 'const int mode=level(12,1,2,4),width=4,bias=6;')
rep('const int chance=4, GRate=256;', 'const int chance=level(13,1,4,7), GRate=256;')
rep('nextK=30;stepK=5;', 'nextK=30;stepK=5;origin=set0(6,.41,.62,.755);')
rep('grantW=1,startCredit=.63', 'grantW=1,startCredit=origin+.01')
rep(' const double lose=2.4;', ' const double lose=set0(8,1.87,2.4,3.05);')
rep(' const double ramp=4.5,pivot=.15;', ' const double ramp=lose*1.875,pivot=set0(7,.018,.15,.31);')
rep('const unsigned shortlist=N<50?0u:(4*arcs<N?5u:12u);','const unsigned shortlist=N<50?0u:(4*arcs<N?level(11,3,5,9):level(11,6,12,19));')
rep('1.0-1.4*frac','1.0-frac/pEnd')
rep('mainPass?0.03:0.01;', 'mainPass?fade:0.01;')
rep('double cutoff=atof(envs("CUT",".845"))','double cutoff=set0(14,.789,.855,.92)')
rep('if(((r>>48)&3)==0&&recent.count>=4)', 'if(int((r>>47)&7)<oldP&&recent.count>=4)')
rep('if(!(a>>47&3)&&recent.count>=4)', 'if(int(a>>46&7)<oldP&&recent.count>=4)')
rep('1+int(((r>>50&65535)*6)>>14);', '1+int(((r>>50&65535)*GAP)>>14);')
rep('if(((r>>43)&7)<3)gap=', 'if(int((r>>43)&7)<coalP)gap=')
rep('int gap=(a>>43&7)<3?', 'int gap=int(a>>43&7)<coalP?')
rep('multiK=4;rough=0;nShift=6;', 'multiK=4;rough=0;nShift=GAP;')
rep('int width=atoi(envs("WIDTH","600")),degree=atoi(envs("DEG","11")),span=atoi(envs("LEN","100"))', 'int width=level(20,285,565,975),degree=level(21,10,16,22),span=100')
rep('chance=atof(envs("DO","1"))','chance=set0(19,0,.55,1)')
rep('portion=atof(envs("QUOTA",".51"))','portion=.42')
rep('wobble=atof(envs("FUZZ",".32"))','wobble=.09')
rep('margin=atof(envs("MARGIN",".25")),bins=atof(envs("BINS","85"))','margin=.11,bins=126')
rep('fee=atof(envs("TOLL",".19"))','fee=.15')
rep('noise=atof(envs("JITTER",".055"))','noise=.044')
add('   int loops=0;\n\n   if(N>=50&&!BEST.p.empty())', '''   if(N>=50&&cur.p.size()){
    int tight=0,blocked=0,alive=0,nn=0;
    double inc=0,sharp=0,sp=0,op=0,avg=0,top=0,sum=0;
    for(int a=0;a<N;a++){
     sp+=double(hi[a]-lo[a])/N;
     tight+=hi[a]-lo[a]<N/20;
     for(int w=0;w<ANC_W;w++)blocked+=__builtin_popcountll(ANC_BS[a*ANC_W+w]);
     int b=cur.at(cur.pos[a]+1);
     alive+=b>=0&&memory0.strength(a,b)>.98;
     int n=min(8,(int)preferred[a].size());
     double scale=.001+38*min(.01,cur.invQG),best=-10,sec=-10,average=0;
     for(int j=0;j<n;j++){
      int h=preferred[a][j];
      double g=(sv(a,h)*cur.invQG-.002*rv(a,h))/scale;average+=g;
      if(g>best)sec=best,best=g;else if(g>sec)sec=g;
     }
     if(n>1){sharp+=best-sec;avg+=best-average/n;nn++;}
     double block=abs(O[a]*cur.PP[N]-PIN[a]*cur.PO[N])*INV_B;
     inc+=min(6.,block/scale);top+=block>.004;sum+=block;op+=min(scale,block);
    }
    fprintf(stderr,"FACT %d %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f\\n",N,double(M)/N,sp/N,double(tight)/N,2.*blocked/N/N,double(alive)/N,sharp/max(nn,1),avg/max(nn,1),inc/N,top/N,sum,op,cur.cost*INV_B,cur.G/N,cur.E/N);
   }''')

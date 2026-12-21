exec(open('core.py').read())
pre('static int multiK,nShift,rough;','''static double deferral,screenR;''')
rep(' double th=1/invT,best=0;', ''' double th=1/invT,best=0,backup=0;''')
rep('   if(!rough)break;\n  }\n  b>>=12;', '''   if(!rough)break;
  }else if(!best&&deferral&&z+screenR*coin+scal0>backup){
   auto gapR=[&](int i,int j){
    if(i==N||j==N)return 0.;
    uint32_t e=junction[i][j];
    return res[i]+bid[j]-(e&524287)*scale+(e>>19)*2e-6;
   };
   double score=z+screenR*coin+min(scal0,deferral*max(gapR(y,d),gapR(o,x)));
   if(score>backup){
    backup=score;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   }
  }
  b>>=12;''')
pre(' double th=1/invT,best=0,backup=0;', ' double scal0=.001+38*s.invQG;')
rep(' const int chance=4, GRate=256;', ''' const int chance=atoi(envs("CH","8")), GRate=256;
 const double deferAt=atof(envs("AT",".6")),award=atof(envs("AD",".93"));
 screenR=atof(envs("SC","1.5"));''')
pre('   double frac=(t-start)*invDur;fraction=frac;', '   deferral=fraction>deferAt?award:0;')
rep(' multiK=4;rough=0;nShift=6;', ' multiK=atoi(envs("K","4"));rough=0;nShift=6;')
put("lab.cpp")

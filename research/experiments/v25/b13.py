exec(open('b7.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int layers;', '''static double explo,protect;static int lockK;
static unsigned long long idR[16];''')
pre(' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));',''' explo=atof(envs("EX",".45"));protect=atof(envs("PROT",".5"));lockK=atoi(envs("LOOP","0"));''')
pre(' if(!precedenceBlock(s,m))return false;', ''' if(lockK)idR[depth]=s.cost+591821LL*s.Ei+1122159LL*s.Gi;''')
rep('  double best=depth?-extension:0.,remain=0;', '  double best=depth?-extension:0.,remain=0,rank=best;')
rep('   best=gain;more=h;remain=val;', '''   if(lockK){
    auto key=static_cast<unsigned long long>(s.cost+h.dC+591821LL*(s.Ei+h.dEi)+1122159LL*(s.Gi+h.dGi));
    int j=depth;while(j<=layers&&idR[j]!=key)j++;
    if(j<=layers)continue;
   }
   auto newLoss=[&](int a,int b){
    if(a>=N||b>=N)return 0.;
    return res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b);
   };
   double loss=max({newLoss(i1,j2),newLoss(i2,j3),newLoss(i3,j1)});
   double f=gain+explo*min(extension,loss);
   if(f>rank){rank=f;best=max(best,gain-protect*extension);more=h;remain=val;}''')
s=s.replace('DP","2','DP","5').replace('START",".45','START",".7').replace('BOUND","2.8','BOUND","2.2').replace('X","2.8','X","2.2').replace('RAMP","2','RAMP","4')
put('lab.cpp')

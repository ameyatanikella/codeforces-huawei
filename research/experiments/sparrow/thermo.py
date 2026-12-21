from swift import *
def thermo(z):
 z=z.replace('const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;', '''const int climate=atoi(envs("MODE","0"));
 double wave=0,quenched=0,age=0,oldBest=-1e10;
 double pace=1.,running=0.;
 const double curve=0.11,cooldown=1,stopsoft=0.982,CH=climate&131072?.34:climate&262144?.011:.059,fade=.05;''')
 z=z.replace('const double factor=2.09,initprice=0.71,pEnd=0.747;', '''const double factor=climate&1?1.26:climate&2?3.15:2.09,
 initprice=climate&4?.24:climate&8?1.25:.71,pEnd=climate&16?.4:climate&32?.91:.747;''')
 z=z.replace('    int changes=0;\n    for(int i=0;i<N;i++){','''    if(mainPass&&shortlist){
     double x=1.;
     if(climate&64)x*=exp(-1.16*frac*(1-frac)*1.55);
     if(climate&128)x*=exp(+1.16*frac*(1-frac)*1.55);
     if(climate&256)x*=exp(-.8*frac*frac);
     if(climate&512)x*=exp(+.75*frac*frac);
     if(climate&1024)x*=clamp((.5+double(na)/N)*.83,.55,1.24);
     if(climate&2048)x*=clamp((1.63-double(na)/N)*1.08,.68,1.45);
     if(climate&4096)x*=clamp(double(N)/410.,.44,1.18);
     if(climate&8192)x*=clamp(410./N,.85,1.65);
     if(climate&16384){
      double pulse=fmod(frac*6.,1.);
      x*=frac<.33?1.:exp(.68-1.36*pulse);
     }
     if(climate&32768){
      if(BEST_F>oldBest+1e-8){oldBest=BEST_F;age=0;}else age+=.0035;
      x*=frac<.53?1.:clamp(.65+age*2.2,.66,1.55);
     }
     if(climate&65536){
      double vol=min(1.,flow.turn*(1+frac*3));
      x*=clamp(1.23-vol,.62,1.5);
     }
     if(climate&524288)x*=clamp(.65+flow.nov*3.,.65,1.45);
     if(climate&1048576)x*=clamp(1.28-flow.nov*3.,.66,1.28);
     if(climate&2097152)x*=1.-.55*clamp((frac-.76)*6.,0.,1.);
     target*=x;
    }
    int changes=0;
    for(int i=0;i<N;i++){''')
 z=z.replace('    if(ema<0)ema=ratio;', '''    if(climate&4194304)ratio=sqrt(ratio*max(.02,rate/target));
    if(ema<0)ema=ratio;''')
 z=z.replace('   if(mainPass&&shortlist&&frac>=nextMerge','   if(mainPass&&shortlist&&frac>=nextMerge')
 assert 'target*=x' in z
 return z
if __name__=='__main__':(b/'thermo.cpp').write_text(thermo(swift(rook())))

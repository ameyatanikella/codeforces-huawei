from pathlib import Path
s=Path('candidate.cpp').read_text().replace(' const int local=1;', ''' const int local=1;
 const double pulse=atof(envs("PULSE","0")),skew=atof(envs("SKEW","0")),freq=atof(envs("FREQ","7"));
 const int near=atoi(envs("NEAR","0"));''' )
s=s.replace('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-1.4*frac);','''    if(mainPass){
     double r=min(1.0,frac*1.04);
     price=1.0+initprice*extra*max(0.0,1.0-1.4*frac)+skew*(1-r)+pulse*(1-r*r)*sin(freq*6.283185307*r);
    }''')
s=s.replace('  if(local && shortlist', '''  if(near&&shortlist && ((rng.s>>46)&15)<(unsigned)near){
   // Move an entire chain one or two links at either end.
   int x=rng.range(N);
   if((rng.s&7)<3&&BADN)x=s.pos[BADA[rng.range(BADN)]];
   int z=s.p[x],e=tableQ[z][rng.range(32)],y=s.pos[e&65535];
   if(y==x||y==x+1)continue;
   int a=x+1,b=y;
   int u=1+rng.range(1+rng.range(20));
   int l=min(a,b),h=max(a,b);
   bool left=(rng.s&16)?rng.s&32:((e>>17)==0);
   int k=a<b?(left?a-u:b+u):(left?a-u:b+u);
   if(k<0||k>N||(a>b&&(k<=l||k>=h)))continue;
   int d=(rng.s&3)?2:4;
   double best=-1e60;
   for(int t=max(0,k-d);t<=min(N,k+d);t++){
    if(a<b?(l<=t&&t<=h):(t<=l||t>=h))continue;
    Move p;p.a=min(l,t);p.b=clamp(t,l,h);p.c=max(t,h)-1;
    deltaBlock(s,p);
    double f=deltaF(s,p,1,price)+1.8*rng.uni()/invT;
    if(f>best)best=f,m=p;
   }
   if(best<-1e30)continue;
  }else if(local && shortlist''')
Path('lab.cpp').write_text(s)

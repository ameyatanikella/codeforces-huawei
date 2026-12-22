from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static bool retried;', '''// Estimate the recoverable part of an arc's deficit from the repairs
// actually reachable in this route, with the dual quote as a prior.
static float refund[505][505];
static double rateLearn;
static bool retried;''')
s=s.replace('  if(z<low)g=k,low=z;', '''  z-=refund[x][y];
  if(z<low)g=k,low=z;''')
s=s.replace('   return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);', '''   return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)+refund[x][y];''')
s=s.replace('    turn(s,w,h,p);return true;', '''    float&est=refund[u][v];
    est+=rateLearn*clamp((gain-room)+low,-.35*scal,.35*scal);
    turn(s,w,h,p);return true;''')
s=s.replace('  if(more.b){\n   if(chainStep', '''  if(depth){
   // The winning extension includes a discounted estimate for its own
   // broken link. A failed search gives only an upper-bound observation.
   float&est=refund[u][v];
   double target=best-room+low;
   if(!more.b)target=min(target,0.);
   est=clamp(double(est)+rateLearn*clamp(target,-.22*scal,.28*scal),-.5*scal,.5*scal);
  }
  if(more.b){
   if(chainStep''')
s=s.replace('swap(dead[i][j],dead[j][i]);','swap(dead[i][j],dead[j][i]);swap(refund[i][j],refund[j][i]);')
s=s.replace(' scan=2;term=.6;', ''' int arm=atoi(envs("MODE","1"));
 rateLearn=arm==1?.07:arm==2?.22:.38;
 scan=2;term=.6;''')
s=s.replace('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(!(iters&131071))for(int a=0;a<N;a++)for(int b=0;b<N;b++)refund[a][b]*=.78f;''')
s=s.replace('    est+=rateLearn*clamp((gain-room)+low,-.35*scal,.35*scal);','    est=clamp(double(est)+rateLearn*clamp(gain-room+low,-.35*scal,.35*scal),-.5*scal,.5*scal);')
Path('bin/crest914/learn.cpp').write_text(s)

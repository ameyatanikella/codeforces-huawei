from hot import *
def focus(z=None):
 z=z or lean()
 z=one(z,'static int multiK,nShift;', '''static int multiK,nShift;
struct Selectors {
 int mode=0,p=15,a=0,b=0;
 double fanSlack=0.,amount=.17;
 void policy(double frac,int&chance){
  bool early=frac<.32,late=frac>.71;
  if(mode&1)chance=early?14:late?14:12;
  if(mode&2)p=16;
  if(mode&4)chance=early?15:(late?13:chance);
  if(mode&8)oldP=frac<.24?1:frac<.43?2:frac<.75?4:5;
  if(mode&16)fanSlack=amount*clamp((frac-.07)*4.,0.,1.);
  if(mode&32)multiK=early?3:late?6:5;
  if(mode&64)activeP=early?2:late?5:4;
  if(mode&128)coalP=early?7:6;
 }
} selectMode;
''')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 selectMode.mode=atoi(envs("MODE","0"));
 selectMode.amount=atof(envs("EXTRA",".18"));''')
 z=one(z,'   oldP=3+(frac<.45?-1:1)*1;','''   oldP=3+(frac<.45?-1:1)*1;
   selectMode.policy(frac,chance);''')
 z=one(z,'  if(shortlist && int(rng.s>>60)<15){','  if(shortlist && int(rng.s>>60)<selectMode.p){')
 z=one(z,'price,pressure*min(10,win.total),carry)', 'price,pressure*min(10,win.total)+(soft?scal*selectMode.fanSlack:0.),carry)')
 return z
if __name__=='__main__':build('focus',trial(focus()))

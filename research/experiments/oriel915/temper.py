from swift import *
def thermostat(z=None,settings=None):
 z=z or lean()
 mode,at,limit,span,eff= settings or ('atoi(envs("MODE","1"))','atof(envs("AT",".71"))','atof(envs("LOW",".7"))','atof(envs("SPAN","12"))','atof(envs("EFF","1.0"))')
 z=one(z,' double reflect=.385;',f''' double reflect=.385;
 // Keep a moving estimate of the temperature near the onset of settling.
 // Use the incumbent as a floor for subsequent exploration. This limit
 // changes only the acceptance allowance, never the saved objective.
 const int behavior={mode};
 const double from={at},lowT={limit},reserve={span},effort={eff};
 double tie=0.,riskLimit=1.e6,resetAt=from;
 int nreset=0;
''')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft){
    if(frac<from){
     if(!tie)tie=1./invT;
     tie+=.005*(1./invT-tie);
    }else if(tie>0.){
     double q=clamp((frac-from)/(stopsoft-from),0.,1.);
     if(behavior&1)invT=max(invT,1./(tie*(1.03+(lowT-1.03)*q)));
     if(behavior&8)pressure*=1.+effort*q*q;
     if(behavior&6){
      double available=tie*reserve*(1.-.80*q*q);
      double slack=s.F()-BEST_F-(price-1.)*(s.cost-BEST.cost)*INV_B-pressure*win.total;
      if((behavior&4)&&frac>=resetAt&&slack<-available){
       s=BEST;win.total=0;win.init(s);high=-1.e20;
       tide.record(s);++nreset;resetAt=frac+.035;
       slack=0.;
      }
      if(behavior&2)riskLimit=max(.15/invT,available+slack);
     }
    }
   }''')
 z=one(z,'   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '   double coin=min(riskLimit,carry>=0?carry:coins[rng.next()&4095]/invT);')
 z=one(z,'  if(soft){\n   d+=relief.add(s,m);', '  if(soft){\n   d+=relief.add(s,m);')
 return z
if __name__=='__main__':build('temper',trial(thermostat()))

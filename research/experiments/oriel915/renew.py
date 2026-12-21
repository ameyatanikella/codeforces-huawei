from thin import *
def renew(z=None):
 z=z or lean()
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 // Reopen the search only after the live walk loses contact with the
 // incumbent. Therm is the local cooling coordinate of an epoch.
 int policy=atoi(envs("MODE","0")),cycles=atoi(envs("CYC","4"));
 double begin=atof(envs("FROM",".52")),jump=atof(envs("JUMP",".19"));
 double churn=atof(envs("GAP",".0015")),until=atof(envs("END",".97"));
 double roundAt=begin,bestSeen=-1.e80,stalled=0.,pulse=-1.,going=0.;
 double hold=(until-begin)/cycles,thermal=0.,peakTemp=0.;int resets=0;
 double warp=atof(envs("WARP","1"));
 ''')
 z=one(z,'   if(adapt&&iters&&(iters&8191)==0){', '''   thermal=pow(frac,warp);
   if(soft&&policy){
    if(BEST_F>bestSeen+1.e-6)bestSeen=BEST_F,stalled=frac;
    bool byLoss=policy&4,back=policy&1;
    if(frac>=roundAt&&frac<until&&(!(iters&2047))){
     double loss=(BEST_F-s.F()+pressure*win.total-(price-1)*(BEST.cost-s.cost)*INV_B)/scal;
     if(!byLoss||loss>churn*N||frac-stalled>.4*hold){
      roundAt=frac+hold;pulse=frac;resets++;
      if(back&&loss>0.&&!BEST.p.empty()){
       s=BEST;win.total=0;win.init(s);
       tide.record(s);high=-1.e30;
       if(policy&32)tide.at+=5000;
      }
      going=frac;peakTemp=jump;
      if(policy&8)peakTemp*=clamp(2.4*(until-frac)+.15,.45,1.);
     }
    }
    if((policy&2)&&pulse>=0&&frac<until){
     double width=min(hold,until-pulse);
     double q=clamp((frac-pulse)/width,0.,1.);
     thermal=clamp(thermal-peakTemp*(1.-q)*(1.-(policy&16?1.92:.0)*q),.04,1.);
    }
   }
   if(adapt&&iters&&(iters&8191)==0){''')
 z=one(z,'pow(decay,frac*(1+curve*(1-frac))*cooldown)', 'pow(decay,thermal*(1+curve*(1-thermal))*cooldown)')
 z=one(z,'pow(Tend/T0,frac)*exp(adj)','pow(Tend/T0,thermal)*exp(adj)')
 return z.replace('pulse=-1.,going=0.','pulse=-1.').replace('going=frac;peakTemp=jump;', 'peakTemp=jump;')
if __name__=='__main__':build('renew',trial(renew()))

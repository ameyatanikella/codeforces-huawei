from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
if name=='estuary':
 s=s.replace('static void anneal(','''static void frontierSearch(State&,RNG&,int,int,double,double);
static void anneal(''').replace(' double reflect=.45;', ''' double reflect=.45;
 // Follow a shadow sequence of legal routes using a narrow displacement DP.
 double project=.18;''')
 s=s.replace('   if(soft&&frac>=reflect', '''   if(soft&&frac>=project&&frac<.97){
    project=frac+.032;
    if(win.total){
     State shadow=BEST;
     State trial=s;
     trial.cost=B+1;
     frontierSearch(trial,pivotRng,5,1,1.,min(deadline,t+.008));
     if(trial.cost<=B){
      if(net.n&&net.n<net.size)copy_n(trial.p.data(),N,net.p[net.n++]);
      if(frac>.43&&trial.F()>shadow.F()&&trial.F()-s.F()+pressure*win.total>(price-1)*(trial.cost-s.cost)*INV_B){
       s=trial;win.total=0;win.init(s);
      }
     }
    }
   }
   if(soft&&frac>=reflect''')
elif name=='riptide':
 s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 // Drive the search by measured distance from the legal region.
 double burden=0,phase=0;''')
 s=s.replace('double frac=(t-start)*invDur;fraction=frac;', '''double elapsedFrac=(t-start)*invDur;
   double frac=elapsedFrac;
   if(shortlist){
    double desired=elapsedFrac+.36*elapsedFrac*(1-elapsedFrac);
    if(soft&&!(iters&8191)){
     burden+=.14*(win.total/double(N)-burden);
     double relative=burden/(.002+2.3*exp(-8*desired));
     double lead=clamp(.044*log(.2+relative),-.05,.1);
     phase+=.09*(lead-phase);
    }
    frac=clamp(desired+phase*min(1.,(1-elapsedFrac)*6),elapsedFrac,1.);
   }
   fraction=frac;''')
 s=s.replace('pressure=scale*.075*.25*control*pow(2.0/.075,u*u);','''pressure=scale*.075*.25*control*pow(2.0/.075,u*u)*clamp(1.+phase*9,.66,1.75);''')
else:raise ValueError(name)
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)

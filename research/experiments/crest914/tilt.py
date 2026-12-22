from pathlib import Path
s=Path('research/sources/former_names/solver_soundings.cpp').read_text()
s=s.replace('const double factor=2.09,initprice=0.71,pEnd=0.747;', '''// Taper the excess token price as the current order approaches the
 // best feasible bill. If it grows again, restore part of the premium.
 const double factor=2.09,initprice=0.71,pEnd=0.747;
 int adjust0=atoi(envs("MODE","1"));
 double floorCost=s.cost*INV_B,extraCost=0;''')
s=s.replace('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','''    if(mainPass){
     double c=s.cost*INV_B;
     floorCost=min(floorCost,c);
     extraCost+=.012*((c-floorCost)-extraCost);
     double x=clamp(extraCost/(scale*N+.00001),.0,.3);
     double q=adjust0==1?.55:adjust0==2?1.3:adjust0==3?.22:.85;
     double aim=clamp(q*(.34+5*x),.12,1.3);
     price=1.+aim*extra*max(0.,1.-frac/(adjust0==3?.48:.72));
    }''')
Path('bin/crest914/tilt.cpp').write_text(s)

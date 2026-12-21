exec((Path(__file__).parent/'aurora.py').read_text())
# Track the magnitude of violations as well as the occurrence of valid
# routes. Adapt the multiplier to bring a soft route gradually home.
change('double control=1.0;', '''double control=1.0;
 double load=0.,filtered=-1.;
 const double gain=atof(envs("GAIN",".027")),initial=atof(envs("OPEN",".72")),floorLoad=atof(envs("FINAL",".38"));
 const double focus=atof(envs("FOCUS",".36")),half=atof(envs("HALF",".29"));''')
change('     if(iters&&!win.total)++feasibleSamples;', '''     if(iters&&!win.total)++feasibleSamples;
     load+=win.total;''')
change('      feasibleSamples=0;', '''      if(!win.freeAll&&frac>=focus){
       double now=load/128.;
       double target=floorLoad+initial*min(1.,N/400.)*exp((.72-frac)/half*2.);
       if(filtered<0)filtered=now;
       filtered+=.26*(now-filtered);
       double delta=log((filtered+1.)/(target+1.));
       control=clamp(control*exp(gain*clamp(delta,-1.4,1.4)),.04,4.);
      }
      load=0.;feasibleSamples=0;''')

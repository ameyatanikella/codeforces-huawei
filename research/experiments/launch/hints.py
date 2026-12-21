t=tag
tag='plainboth'
exec((d/'forecast.py').read_text())
tag=t
s=s.replace('envs("DIR","2")','envs("DIR","1")')
s=s.replace('static double skip0=0;', (d/'hints.inc').read_text()+'\nstatic double skip0=0;')
s=s.replace(' Flow{',' Flow{')
s=s.replace(' const double ramp=lose', ' prospects.setup();RNG newr(9922128791ULL);int roll=0;\n const double ramp=lose')
s=s.replace('  extension=recovery/invT;', '''  if(shortlist&&(iters&((1<<prospects.div)-1))==0){
   prospects.assess(s,roll,price,newr);
   if(++roll==N)roll=0;
  }
  extension=recovery/invT;''')
s=s.replace('  }else if(shortlist && (rng.s>>60)', '''  }else if(shortlist&&int((rng.s>>40)&15)<prospects.choose){
   if(!prospects.proposeOne(s,rng,m))continue;
  }else if(shortlist && (rng.s>>60)''')

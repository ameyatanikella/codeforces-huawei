t=tag
tag='plainboth'
exec((d/'forecast.py').read_text())
tag=t
s=s.replace('envs("DIR","2")','envs("DIR","1")')
s=s.replace('static double skip0=0;', (d/'tiles.inc').read_text()+'\nstatic double skip0=0;')
s=s.replace(' const double ramp=lose',' pieces.setup();\n const double ramp=lose')
s=s.replace('  extension=recovery/invT;', '''  if(shortlist&&!(iters&((1<<pieces.life)-1)))pieces.sample(s,fraction);
  extension=recovery/invT;''')
s=s.replace('  }else if(shortlist && (rng.s>>60)', '''  }else if(shortlist&&int((rng.s>>40)&15)<pieces.prob){
   if(!pieces.move(s,rng,m))continue;
  }else if(shortlist && (rng.s>>60)''')

exec(open('build7.py').read().rsplit("put('lab.cpp')",1)[0])
pre('static State stash', Path('doublelink.inc').read_text())
pre(' const int liftR=', ''' paths=atoi(envs("PATHS","4"));farReach=atoi(envs("REACH","28"));
 const int duo=atoi(envs("DUO","4"));''')
rep('  }else if(shortlist && (rng.s>>60)<(unsigned)mode){','''  }else if(shortlist&&int(rng.s>>51&31)<duo){
   if(!doubleLink(s,rng,m))continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){''')
put('lab.cpp')

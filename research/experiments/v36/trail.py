exec(open('rapid.py').read())
add('static State stash',inc('seam'))
rep(' double fraction=0;', ' const double take=atof(envs("TAKE",".59"));double fraction=0;')
rep('   if(N>=20&&(iters&16383)==0){','''   if(soft&&frac>=take){
    static Trail running;
    running.run(s,win,rng,deadline,price,pressure,invT,shortlist);
    break;
   }
   if(N>=20&&(iters&16383)==0){''')

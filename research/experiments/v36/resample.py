exec(open("reach.py").read())
add(' void solve(State&s,double stop){',inc('resample'))
rep('   if(mainPass&&shortlist)net.save(s,frac);','''   if(mainPass&&shortlist)net.save(s,frac);
   if(soft&&frac>=net.nextDraw&&frac<.974){
    net.nextDraw=frac+net.drawSpan;
    net.draw(s,win,rng,1./invT,price,pressure,deadline);
    net.seconds+=elapsed()-t;
   }''')
add('    double oldscore=BEST_F,tm=elapsed();', '''    fprintf(stderr,"DRAWS %d %d %lld %lld %.9f %.6f\\n",net.rounds,net.edits,net.pushed,net.support,net.gain,net.seconds);''')
rep(' int size=1180,follow=0;', ' int size=atoi(envs("SIZE","1770")),follow=0;')
rep(' double start=0.283,next=start;', ' double start=atof(envs("ENTRY",".18")),next=start;')

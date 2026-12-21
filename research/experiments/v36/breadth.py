exec(open('current.py').read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('breadth'))
rep('    if(ema<0)ema=ratio;', '''    if(mainPass&&shortlist)ratio=breadth0.update(s,frac,ratio,goal,1./(invT*scale),pressure/scale,rate);
    if(ema<0)ema=ratio;''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ' if(mainPass)breadth0.print();')

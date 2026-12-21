exec(open("preferences.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc("chronology"))
add('  sort(dueOrder,dueOrder+m,','  constrain(s,l,r,rev);')
add('    if(expires==at)choices={},choices.mark(w);','''    if(policy&2)choices=choices|(seats[at]&a);
    if(policy&4)choices=choices|(a&Mask{heads.a<<1,(heads.b<<1)|(heads.a>>63)});
    if(policy&1)choices=choices&seats[at];''')
rep('     if(z.early>at||z.late<at||(i!=w&&expires<at+z.len)||(z.pred&a))continue;', '''     if(z.early>at||z.late<at||(i!=w&&expires<at+z.len)||(z.pred&a)||((policy&1)&&!seats[at].has(i)))continue;''')
add(' void prepare(const State&s,RNG&rng,int l,int r,bool rev){',''' Mask seats[505];int policy=atoi(envs("POLICY","9")),around=atoi(envs("AROUND","2")),stay=atoi(envs("STAY","2"));
 double threshold=atof(envs("MINF",".013"));''')

exec((Path(__file__).parent/'drift.py').read_text())
change(' double sens=atof(envs("SENS",".65")),goalTune=atof(envs("GOAL","1.")),startLag=atof(envs("START",".28"));\n int tau=atoi(envs("TAU","8"));',''' constexpr double sens=.92,goalTune=1.1,startLag=.28;
 constexpr int tau=15;''')
change('double observe(const State&s,int n,double goal,int changed,double target,double alpha,double mobile){','''// Compare one batch with a longer period. A route that cycles
 // among the same few links has low sustained displacement even
 // when the number of changes in each batch is large.
 double observe(const State&s,int n,double goal,int changed,double target,double alpha){''')
change('drift.observe(s,tau,goal,changes,target,sens,0.)','drift.observe(s,tau,goal,changes,target,sens)')

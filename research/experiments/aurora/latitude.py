exec((Path(__file__).parent/'boreal.py').read_text())
a=s.index(' double reach=atof')
b=s.index(' double observe',a)
s=s[:a]+''' constexpr static double reach=.48,location=.24;
'''+s[b:]
a=s.index(' double sens=atof')
b=s.index(' static Pivot',a)
s=s[:a]+''' constexpr double sens=.86,goalTune=1.1,startLag=.28;
 constexpr int tau=12;
'''+s[b:]
change('double observe(const State&s,int n,double goal,int changed,double target,double alpha,double mobile){','''// Measure persistence over three intervals. Use both changes in
 // adjacency and travel distance to distinguish wandering from
 // brief permutations inside the same cluster.
 double observe(const State&s,int n,double goal,int changed,double target,double alpha){''')
change('drift.observe(s,tau,goal,changes,target,sens,0.)','drift.observe(s,tau,goal,changes,target,sens)')

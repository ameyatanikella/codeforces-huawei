# Interpolate between existing shortlist lengths. Use one extra slot on
# a proportionate number of rows when the expected width is fractional.
change('static void fillQ(int u,unsigned sh){\n int cs=min(sh,(unsigned)PREFN[u]);','''static void fillQ(int u,unsigned sh){
 int cs=min(int(sh/N)+(u<int(sh%N)),PREFN[u]);''')
change('const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);','const unsigned shortlist=N<50?0u:6*N+7*min(2*arcs,N);')
# sh is also passed to propose. Keep that value in range.
change('propose(s,rng,m,shortlist)', 'propose(s,rng,m,(shortlist+N/2)/N)')
change('double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;','''auto ramp=[](double x){return clamp(x-.5,0.,1.);};
   double cutoff=.82+.09*ramp(N/150.)*ramp(mobility/(.22*N*N))*ramp(2.-M/(3.*N));''')

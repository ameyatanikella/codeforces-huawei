from build import *
s=replace(base,'static void polish(',(d/'ice.inc').read_text()+'\nstatic void polish(')
p=(d/'ringtest.py').read_text()
p=p[p.index("s=replace(s,' vector"):p.index("save('ringbench'")]
p=p.replace('static Rings w;w.apply(z,1e8);','''rare=13;activeP=4;oldP=4;GAP=6;coalP=5;conf=1.5;prior=.06;
  rent=.05;weightR=.9;limitR=.5;pruneR=.7;scal=.001+38*min(.01,z.invQG);
  layers=7;nextK=30;stepK=invK=5;timeoutR=17;caution=.6;tick=timeoutR+1;
  makeCandidates();initQ(13);prepareIncoming();updateCoalitions(z,rng);
  refreshValues(z);refreshBad(z);for(int i=0;i<N;i++)rerank(z,i),fillQ(i,13);
  ice(z,rng,elapsed()+.032);''')
exec(p)
save('icebench',s)

from build import *
w=(d/'worm.inc').read_text().replace('j<g?j+z:j+z','j+z')
w=w.replace('if(scheme&2)K=5,spread=3;', 'if(scheme&2)K=7,spread=4;')
w=w.replace(' double t=0,restart=.12,adjust=0;', ''' double period=(scheme&8)?1.:.34;
  net.n=0;net.next=0;net.start=.0;net.size=1560;
  double t=0,restart=period,adjust=0;
  int hit=0,skipped=0,improve=0;
  D=16;
  int debt=0;''').replace('  if(scheme&8)D=32;', '')
w=w.replace('restart+=.12;', '''restart+=period;
    if(net.n&&t<.94){net.solve(s,min(end,elapsed()+.009),max(0,net.n-640));w.init(s);}
    adjReset();
    fee=.17;
    debt=0;'''.replace('adjReset();','adjust=0;'))
w=w.replace('  while((t=(elapsed()-start)/(end-start))<1.){','''  fee=.16;
  double stop=end-(end-start)*.066;
  while((t=(elapsed()-start)/(stop-start))<1.){
   net.save(s,t);''').replace('fmod(t,.12)/.12','fmod(t,period)/period').replace('double temp=(scheme&16?0.0:.037)*pow(.16,frac)*exp(adjust);','double temp=(scheme&16?.065:.035)*pow(.32,frac)*exp(adjust);')
w=w.replace('fee=(scheme&32)?2.:.043+frac*frac*.29;','fee=clamp(fee*exp(.038*(w.total?.18:-.82)),.08,1.3);if(scheme&32)fee=.28;')
w=w.replace('hold=.16+temp*3;noise=.054+.02*(1-frac);','hold=.18+temp*3;noise=(scheme&64?.032:.07)+.02*(1-frac);')
w=w.replace('    if(chain(s,w', '''    if(w.total&&(r.next()&3)==0){
     int x=1+r.range(w.total);g=lower_bound(w.prefix+1,w.prefix+N+1,x)-w.prefix-(r.next()&1);
    }
    if(chain(s,w''')
w=w.replace('     if(!w.total)offerBest(s);','''     if(!w.total){
      hit++;improve+=s.F()>BEST_F;offerBest(s);
     }else debt++;
     if((scheme&128)&&w.total&&debt>32){debt=0;s=BEST;w.init(s);w.total=0;}
''')
w=w.replace('  s=BEST;fprintf','  s=BEST;if(net.n)net.solve(s,end);fprintf(stderr,"hit %d better %d ",hit,improve);fprintf')
w=w.replace('if(w.HIK[a]+dx','if(!w.freeAll&&(w.HIK[a]+dx').replace('w.LOK[c-1]+dy>5)return;','w.LOK[c-1]+dy>5))return;')
w=w.replace('  lists(s);','  lists(s);w.freeAll=true;for(int u=0;u<N;u++)if(lo[u]||hi[u]!=N-1)w.freeAll=false;')
if __name__=='__main__':(b/'gap2.cpp').write_text(probe(s,w,'static GapWalk z;z.run(cur,rng,elapsed()+TL);'))

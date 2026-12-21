exec((d/'forge.py').read_text())
s=s.replace(' int locked[506][506]',' int firstHit=1,third=4,shuffle=2;double confidence=.03,heatLow=.022,transfer=1.;\n int locked[506][506]')
s=s.replace('  tabu=atoi(envs("TABU","25"));','''  tabu=atoi(envs("TABU","5"));
  third=atoi(envs("TRIALS","4"));firstHit=atoi(envs("FIRST","1"));shuffle=atoi(envs("SHUFFLE","3"));
  confidence=atof(envs("CHANCE",".03"));heatLow=atof(envs("LOW",".019"));transfer=atof(envs("FLEX","1."));''')
s=s.replace('envs("CUT",".88")','envs("CUT","1.05")').replace('envs("BEAM","5")','envs("BEAM","3")').replace('envs("FINE",".06")','envs("FINE",".028")').replace('envs("DEEP","7")','envs("DEEP","10")')
s=s.replace('   int rev=r.next()&1;', '''   int rev=r.next()&1;
   int o=step?0:r.range(8)<shuffle?r.range(8):0;
   int skipFirst=r.range(8)<shuffle;''')
s=s.replace('int i=left?s.pos[invQ[v][k>>1]]+1:cut;', 'int i=left?s.pos[invQ[v][((k>>1)+o)%min(nr[v],10)]]+1:cut;')
s=s.replace('int j=left?cut:s.pos[PREF[u*24+(k>>1)]&65535];','int j=left?cut:s.pos[PREF[u*24+((k>>1)+o)%min(12,PREFN[u])]&65535];')
s=s.replace('for(int trial=0;trial<6;trial++){','for(int pass0=0;pass0<third;pass0++){int trial=pass0^skipFirst;')
s=s.replace('if(gain>maxClose)maxClose=gain,close=h,closeCost=diff;', '''if(gain>maxClose){
      maxClose=gain;close=h;closeCost=diff;
      if(firstHit&&step>=firstHit-1)goto complete;
     }''')
s=s.replace('   auto remember=[&](Move h){','   complete:\n   auto remember=[&](Move h){')
s=s.replace('if(best<=maxClose+.10*scale','if((firstHit&&step>=firstHit-1)||best<=maxClose+.10*scale')
s=s.replace('N*(.04+.45*(1.-f)*(1.-f))','N*(heatLow+.64*pow(1.-f,2.35))')
s=s.replace('double t=clamp((elapsed()-start)*elapsedRatio,0.,1.);','double t=clamp(f,0.,1.);')
s=s.replace('double fee=scale*(t>.96?2.:penalty*(1.+6.*t*t*t));','double fee=scale*transfer*(t>.955?2.:penalty*(1.+11.*t*t*t*t));')
s=s.replace('if(!(i&31))net.save(s,t);','if(!(i&15))net.save(s,t);')
s=s.replace('*(.3+1.4*r.uni()),r))','*(.05+2.75*r.uni()*r.uni()),r))')
s=s.replace('   if(f>.1+.14*memory0.seen)memory0.update(s);','''   if(f>.1+.14*memory0.seen)memory0.update(s);
   if(f>=.54+.1*tests&&f<.97){
    ++tests;
    State b=BEST;net.solve(b,end,max(0,net.n-780));
    if(!BEST.p.empty()&&BEST_F>s.F()+confidence*scale){
     s=BEST;w.total=0;w.init(s);
    }
   }''')

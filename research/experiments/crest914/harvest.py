from pathlib import Path
s=Path('research/sources/former_names/solver_soundings.cpp').read_text()
s=s.replace('static void polish(State&s,double deadline){','''// Reopen the best legal route in short independent searches.
// Each chain gets a fixed allowance; return to the best at the next sweep.
static void harvest(State&s,RNG&r,double stop){
 WindowPenalty w;
 const int plan=atoi(envs("MODE","1"));
 fill_n(w.multiplier,N,4);
 int count=0;
 while(elapsed()<stop){
  s=BEST;w.init(s);w.total=0;
  ++tick;
  refreshBad(s);updateCoalitions(s,r);
  double scale=.001+38*min(.01,s.invQG);
  double temp=scale*(plan==2?.065:plan==3?.018:.035);
  int n=plan==4?900:2700;
  for(int h=0;h<n;h++){
   if(!(h&127)&&elapsed()>stop)return;
   int u=h%4||!BADN?r.range(N):BADA[r.range(BADN)];
   int j=s.pos[u]+1;
   if(j==N||!PREFN[u])continue;
   int b=s.pos[PREF[24*u+r.range(min(12,PREFN[u]))]&65535];
   if(b==j||b+1==j)continue;
   bool right=r.range(2);
   int run=right?coalFwd[s.p[b]]:coalBwd[u];
   int len=r.range(3)?1+r.range(5):run;
   int c=right?b+len:j-len;
   if(c<0||c>N||(j>b&&(c<=b||c>=j)))continue;
   Move m;m.a=min({j,b,c});m.c=max({j,b,c})-1;m.b=j+b+c-1-m.a-m.c;
   if(w.HIK[m.a]+m.c+1-m.b>8||w.LOK[m.b]+m.b-m.a>8)continue;
   deltaBlock(s,m);
   double allowance=temp*(1.-.85*h/n)*coins[r.next()&4095];
   double d=deltaF(s,m,1)+allowance;
   if(d< -1.4*scale||!precedenceBlock(s,m))continue;
   double pressure=scale*(.022+.12*h/n);
   int diff=w.delta(s,m,w.before(m),[](int){return false;});
   if(diff==w.forbidden)continue;
   if(d>diff*pressure)turn(s,w,m,diff);
   else{
    prevDepth=14;extension=scale*.28;jitterR=.19*scale/65536;
    if(!chainStep(s,w,m,d,1.,pressure,prevDepth))continue;
   }
   if(!w.total)offerBest(s);
  }
 }
}
static void polish(State&s,double deadline){''')
s=s.replace('    w.apply(cur,rng,TL*.98);','''    w.apply(cur,rng,TL*.925);
    harvest(cur,rng,TL*.98);''')
Path('bin/crest914/harvest.cpp').write_text(s)

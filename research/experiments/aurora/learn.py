# A proposal is credited only if the requested edge is present after the
# move and still present at the next feedback sample. Use a Beta(1,1)
# prior and probability matching with square-root exploration.
inject('static inline bool quick(','''struct Credit{
 int trial[4]={},won[4]={},action[505]={},dest[505]={},arm=-1,a,b;
 int select(int i,int total){
  double x=sqrt((1.+won[i])/(2.+trial[i])),y=sqrt((1.+won[i+1])/(2.+trial[i+1]));
  return clamp(int(.5+total*x/(x+y)),1,total-1);
 }
 void propose(int k,int recentSource,int u,int v){
  arm=k*2+recentSource;
  trial[arm]++;a=u;b=v;
 }
 void observe(const State&s){
  if(arm>=0&&s.pos[a]+1==s.pos[b])action[a]=arm+1,dest[a]=b;
 }
 void update(const State&s,int&chance){
  for(int i=0;i<N;i++)if(action[i]&&s.pos[i]+1==s.pos[dest[i]])won[action[i]-1]++;
  fill_n(action,N,0);
  oldP=8-(select(0,8)+select(2,8)+1)/2;
  int w=won[0]+won[1],t=trial[0]+trial[1];
  won[0]=w;trial[0]=t;won[1]=won[2]+won[3];trial[1]=trial[2]+trial[3];
  chance=16-select(0,16);
  fill_n(won,4,0);fill_n(trial,4,0);
 }
} credit;''')
change(' if(int((r>>47)&7)<oldP&&recent.count>=4){',''' bool hist=int((r>>47)&7)<oldP&&recent.count>=4;
 if(hist){''')
change(' int y=s.pos[v];\n if(y==x||y==x+1)return false;', ''' credit.propose(0,hist,u,v);
 int y=s.pos[v];
 if(y==x||y==x+1)return false;''')
change(' if(int(a>>46&7)<oldP&&recent.count>=4){',''' bool hist=int(a>>46&7)<oldP&&recent.count>=4;
 if(hist){''')
change(' int j=s.pos[v];if(i==j||i-1==j)return false;', ''' credit.propose(1,hist,u,v);
 int j=s.pos[v];if(i==j||i-1==j)return false;''')
change('const int chance=8, GRate=256;','int chance=8;const int GRate=256;')
change('  extension=recovery/invT;', '  extension=recovery/invT;credit.arm=-1;')
change('    double rate=(accepted-last)/8192.0;', '    if(shortlist&&recent.count>=4)credit.update(s,chance);\n    double rate=(accepted-last)/8192.0;')
change('    mirror(s,win,shortlist);','    mirror(s,win,shortlist);credit=Credit{};')
change('      ++accepted;if(!win.total)offerBest(s);','      ++accepted;credit.observe(s);if(!win.total)offerBest(s);')
change('  accepted++;\n  if(!win.total', '  accepted++;credit.observe(s);\n  if(!win.total')

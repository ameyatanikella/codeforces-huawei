from build import *
# Learn the frequency of archive proposals from requested arcs that
# actually survive to a subsequent batch of the walk. A chain can land
# somewhere else, so credit only the exact requested join.
def feedback(s,immediate=False):
 s=replace(s,'static int oldP=2,GAP=6,coalP=3;', '''static int oldP=2,GAP=6,coalP=3;
struct Evidence{
 int uses[4]={},joins[4]={},end[505]={},owner[505]={},rate[2]={4,4};
 int source=-1,a,b;
 void landed(const State&s){
  if(source<0||s.at(s.pos[a]+1)!=b)return;
  end[a]=b;owner[a]=1+source;
 }
 void reward(int u,int v){
  if(owner[u]&&v==end[u])joins[owner[u]-1]++;
  owner[u]=0;
 }
 void refresh(){
  for(int j=0;j<4;j+=2){
   if(uses[j]&&uses[j+1]){
    double x=(joins[j]+1.)/(uses[j]+2.),y=(joins[j+1]+1.)/(uses[j+1]+2.);
    rate[j/2]=clamp(int(.5+8*y/(x+y)),1,7);
   }
   for(int k=j;k<j+2;k++){uses[k]/=2;joins[k]/=2;}
  }
 }
} evidence;''')
 for idx,old,rand in [(0,'int((r>>47)&7)<oldP&&recent.count>=4','int((r>>47)&7)'),(1,'int(a>>46&7)<oldP&&recent.count>=4','int(a>>46&7)')]:
  s=replace(s,' if('+old+'){',f''' bool archive={rand}<evidence.rate[{idx}]&&recent.count>=4;
 evidence.source={2*idx}+archive;
 if(recent.count>=4)evidence.uses[evidence.source]++;
 if(archive){{''')
 if "oldP>int(r" in s:s=replace(s,' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){',' if(archive){')
 s=replace(s,' int z=side?y+gap:x+1-gap;', ''' evidence.a=u;evidence.b=v;
 int z=side?y+gap:x+1-gap;''')
 s=replace(s,' k=kept;\n m.a=min({i,j,k});',' k=kept;evidence.a=u;evidence.b=v;\n m.a=min({i,j,k});')
 s=replace(s,'    double goal=N*(1-exp','    evidence.refresh();\n    double goal=N*(1-exp')
 s=replace(s,'changes+=h!=v;h=v;', 'if(h!=v)evidence.reward(s.p[i],v);else evidence.owner[s.p[i]]=0;changes+=h!=v;h=v;')
 s=replace(s,'  extension=recovery/invT;', '  evidence.source=-1;extension=recovery/invT;')
 s=replace(s,'      ++accepted;if(!win.total)offerBest(s);','      evidence.landed(s);++accepted;if(!win.total)offerBest(s);')
 s=replace(s,'  accepted++;\n  if(!win.total&&(d>0', '  evidence.landed(s);accepted++;\n  if(!win.total&&(d>0')
 if immediate:
  s=replace(s,'  end[a]=b;owner[a]=1+source;', '  if(recent.count>=4)joins[source]++;')
  s=replace(s,'if(h!=v)evidence.reward(s.p[i],v);else evidence.owner[s.p[i]]=0;','')
 return s
sp=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
save('compassrose',feedback(sp))
save('drifter',feedback(sp,True))
save('barometer',feedback(base))

from hot import *
def steady(z=None,g='.35',port='0.19'):
 # Lifetime evidence from samples of the SA route, applied in both directions.
 z=z or lean()
 z=one(z,'static double rent;', '''struct Traces{
 struct Counter{int span,visits,last;};
 Counter count[505][505];
 int tick=0;double unit=0,refresh=.18;
 bool active=false;
 void add(const State&s){
  tick++;
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];if(mirrored)swap(u,v);
   auto &c=count[u][v];
   if(!c.last||c.last+1<tick)++c.visits;
   ++c.span;c.last=tick;
  }
 }
 float bias[505][505];
 void update(const State&s){
  unit=.001+38*min(.01,s.invQG);
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   auto &c=count[i][j];
   if(!c.span)continue;
   double w=.44*c.span+(1-.44)*3*c.visits;
   bias[i][j]=w/(.025*tick+w);
  }
 }
 float prior(int u,int v)const{return !active?0:mirrored?bias[v][u]:bias[u][v];}
} memory;
static double rent;''')
 z=one(z,'  int k=count++;\n  while(k&&key[k-1]<value){','  value+='+g+'*memory.prior(u,v)*4.9;\n  int k=count++;\n  while(k&&key[k-1]<value){')
 z=one(z,'   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){','''   if(soft&&!(iters&1023)&&frac>.015&&frac<.945)memory.add(s);
   memory.active=frac>='''+port+'''&&frac<.97;
   if(soft&&memory.active&&frac>=memory.refresh){
    memory.update(s);memory.refresh=frac+.066;
   }
   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){''')
 z=one(z,' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);',' if(memory.active)memory.update(s);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);')
 z=one(z,'double x=weight[u][v]-alpha*res[u];','double x=weight[u][v]-alpha*res[u]+'+g+'*memory.unit*memory.prior(u,v);')
 return z
if __name__=='__main__':build('steady',trial(steady(hot(flags=31))))

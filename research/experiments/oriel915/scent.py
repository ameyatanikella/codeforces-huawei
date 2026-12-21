from hot import *
def scent(z=None):
 z=z or lean()
 z=one(z,'static double rent;',inc('scent')+'\nstatic double rent;')
 z=one(z,'  int k=count++;\n  while(k&&key[k-1]<value){','''  if(scent.enabled&4)value+=scent.share0*scent.bias[u][v]*4.9;
  int k=count++;
  while(k&&key[k-1]<value){''')
 z=one(z,' if(int((r>>47)&7)<oldP&&recent.count>=4){', ''' if((scent.enabled&2)&&int(r>>32&15)<scent.share){
  int h=scent.pick(u,s.at(x+1),r>>51);if(h>=0)e=v=h;
 }else if(int((r>>47)&7)<oldP&&recent.count>=4){''')
 z=one(z,' if(int(a>>46&7)<oldP&&recent.count>=4){', ''' if((scent.enabled&1)&&int(a>>32&15)<scent.share){
  int h=scent.pick(u,s.at(i),a>>51);if(h>=0)e=v=h;
 }else if(int(a>>46&7)<oldP&&recent.count>=4){''')
 z=one(z,' for(int u=0;u<N;u++)for(int v=0;v<N;v++)\n   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));', ''' for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   double note=(scent.enabled&8)?scent.bonus*unit*scent.bias[u][v]:0.;
   rebate[u][v]=float(strength*(clamp(risk(u,v)-hurdle,0.,limit)+note));
  }''')
 z=one(z,'  tc=reply.entries(s,g,options,tc);', '''  tc=reply.entries(s,g,options,tc);
  if(scent.enabled&16){
   auto send=[&](int i,int j,int k){
    if(i==j||i==j+1||i==k||j==k||k<0||k>N||tc>=61)return;
    if(i<j?(i<k&&k<j):(k<j||k>i))return;
    options[tc++]={i,j,k};
   };
   int need=2;
   for(int r=0;r<scent.ns[u]&&need;r++){
    int t=scent.succ[u][r];
    if(t==v)continue;
    int j=s.pos[t];send(g,j,j+1);send(g,j,g-1);--need;
   }
   need=2;
   for(int r=0;r<scent.np[v]&&need;r++){
    int t=scent.pred[v][r];
    if(t==u)continue;
    int i=s.pos[t]+1;send(i,g,g+1);send(i,g,i-1);--need;
   }
  }''')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 scent.mode=atoi(envs("MODE","0"));
 scent.share=atoi(envs("SH","4"));
 scent.depth=atoi(envs("DEPTH","5"));
 scent.bonus=atof(envs("BONUS",".078"));
 scent.span=atof(envs("MASS",".44"));
 scent.share0=atof(envs("RANK",".38"));
 scent.start=atof(envs("FROM",".19"));
 scent.stop=atof(envs("TO",".97"));
 double until=atof(envs("STOP",".945"));''')
 z=one(z,'   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){','''   if(soft&&!(iters&1023)&&frac>.015&&frac<until)scent.add(s);
   scent.enabled=(frac>=scent.start&&frac<scent.stop)?scent.mode:0;
   if(soft&&scent.enabled&&frac>=scent.refresh){
    scent.rebuild(s);scent.refresh=frac+.066;
   }
   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){''')
 z=one(z,' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);', ' if(scent.enabled)scent.rebuild(s);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);')
 z=one(z,'double x=weight[u][v]-alpha*res[u];','double x=weight[u][v]-alpha*res[u]+((scent.enabled&32)?scent.share0*scent.unit*scent.bias[u][v]:0.);')
 z=one(z,'  if(soft&&!(iters&1023)','  if(soft&&!(iters&1023)')
 return z
if __name__=='__main__':build('scent',trial(scent()))

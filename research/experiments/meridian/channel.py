from compass import *
def channel(z,m=None):
 a=(D/'channel.inc').read_text()
 z=replace(z,'static double rent;',a+'\nstatic double rent;')
 z=replace(z,'static int layers;', (D/'channelin.inc').read_text()+'\nstatic int layers;')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n channel.init('+(str(m)if m is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(channel.ready&&!(channel.mode&64)){
   double h=p<0?0.:forgone*r-bid[v]*r;
   double score=channel.predict(s,u,v,reg,z,h,fee,du,dv,pu,pv,false);
   value+=channel.ratio*(.442*score-value-(i+1==j?2.7:0.)-(p>=0?trust[p]*(channel.mode&128?.083:.027):0.));
  }
  int k=count++;
  while(k&&key[k-1]<value)''')
 z=replace(z,'mirror(s,win,shortlist);','channel.ready=false;channel.stamp=frac;mirror(s,win,shortlist);')
 z=replace(z,'   if(soft&&frac>=archStart','''   if(soft&&frac>=channel.stamp&&frac<.973){
    channel.prep(s,frac);
    if(!(channel.mode&16))inward(s);
    if(channel.mode&32)for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
   }
   if(soft&&frac>=archStart''')
 return z
if __name__=='__main__':
 from crossing import audit
 z={'channel':channel(baseline()),'channelN':channel(rank(corrected(source(),1),128))}
 if len(sys.argv)>1:
  many({'channelAud':audit(replace(z['channel'],'struct Filter{','static int debt=0;\nstruct Filter{'))})
  cpumany(z)
 else:print({k:len(v)for k,v in z.items()})

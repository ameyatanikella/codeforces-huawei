from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
a=s.index('// Take a candidate arc')
b=s.index('struct Drift',a)
s=s[:a]+'''// The unfilled slot can take a piece from anywhere in the order.
// Reserve its source as the next slot and keep the best closed cycle.
static bool cycleSlots(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int len=1+r.range(5),path[12],best[12],count=0;
 int a=path[0]=r.range(N-len+1);
 double gain=0,coin=coins[r.next()&4095]/invT,limit=-coin;
 auto edge=[&](int i,int j){return sv(i,j)*s.invQG-.002*rv(i,j);};
 for(int d=0;d<9;d++){
  int i=path[d],u=s.at(i-1),v=s.at(i+len);
  double base=edge(u,s.p[i])+edge(s.p[i+len-1],v);
  double next=-1e30,raw=0;int at=-1;
  for(int z=-1;z<20;z++){
   int j;
   if(z<0){if(!d)continue;j=a;}
   else if(z<10){
    if(u<0||z>=PREFN[u])continue;
    j=s.pos[PREF[24*u+z]&65535];
   }else{
    if(v<0||z-10>=nr[v])continue;
    j=s.pos[invQ[v][z-10]]-len+1;
   }
   if(j<0||j+len>N)continue;
   if(z>=0){
    int t=0;while(t<=d&&abs(path[t]-j)>len)t++;
    if(t<=d)continue;
   }
   int diff=0;
   for(int k=0;k<len;k++){
    int x=s.p[j+k],q=w.distance(x,i+k);
    if(q>8){diff=1000000;break;}
    diff+=q*w.weight[j+k]-w.D[j+k];
   }
   if(diff>500000)continue;
   double f=edge(u,s.p[j])+edge(s.p[j+len-1],v)-base-pressure*diff;
   f-=price*INV_B*((s.PO[i]-s.PO[j])*(s.PP[j+len]-s.PP[j])-(s.PP[i]-s.PP[j])*(s.PO[j+len]-s.PO[j]));
   if(z<0){
    if(gain+f>limit)limit=gain+f,count=d+1,copy_n(path,count,best);
   }else{
    double key=f+coins[r.next()&4095]*1.4/invT;
    if(key>next)next=key,raw=f,at=j;
   }
  }
  if(at<0||gain+raw< -1.8*scal)break;
  gain+=raw;path[d+1]=at;
 }
 if(!count)return false;
 State q=s;int diff=0;
 for(int t=0;t<count;t++)for(int k=0;k<len;k++){
  int i=best[t]+k,j=best[(t+1)%count]+k;
  int x=q.p[i]=s.p[j];
  diff+=w.distance(x,i)*w.weight[j]-w.D[j];
 }
 q.init(q.p);
 if(q.cost>B||q.F()-s.F()-(price-1)*INV_B*(q.cost-s.cost)-pressure*diff+coin<=0)return false;
 for(int t=0;t<count;t++)for(int k=0;k<len;k++){
  int i=best[t]+k,x=q.p[i];
  for(int v:pred[x])if(q.pos[v]>=i)return false;
  for(int v:succ[x])if(q.pos[v]<=i)return false;
 }
 s=move(q);w.init(s);
 for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
 w.total=w.prefix[N];
 if(!w.total)offerBest(s);
 return true;
}
''' +s[b:]
a=s.index('   if(soft&&frac>=archStart')
b=s.index('   if(soft&&dual',a)
s=s[:a]+'''   if(soft&&frac>.24)for(int i=0;i<3;i++)accepted+=cycleSlots(s,win,rng,invT,price,pressure);
'''+s[b:]
if name=='skiffx':s=s.replace('len=1+r.range(5),path','len=1+r.range(2),path').replace('i<3;i++)accepted','i<7;i++)accepted')
if name=='cutterx':s=s.replace('len=1+r.range(5),path','len=2+r.range(8),path').replace('1.4/invT','0.65/invT')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)

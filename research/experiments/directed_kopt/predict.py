from common import *
def build(params,parent=None):
 z=base()if parent is None else parent
 block=source('rank')
 block=block[:block.index('static int learnRank(')].replace(' double cf[NF]={};','')
 assert len(params)==28
 coef='static constexpr double COEFF[NF]={'+','.join('%.5g'%t for t in params)+'};\n'
 z=z.replace('static void makeCandidates()',source('alpha')+block+coef+source('predict')+'\nstatic void makeCandidates()')
 def sub(a,b,m=1):
  nonlocal z
  assert z.count(a)==m,(a,z.count(a));z=z.replace(a,b)
 sub('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','return forecast.key(a,x,false)>forecast.key(a,y,false);')
 sub('double x=weight[u][v]-alpha*res[u];','double x=forecast.key(u,v,true);')
 sub('  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(forecast.enabled&&forecast.blend)value+=(forecast.blend)*(forecast.model[u][v]-(i+1==j?2.:0.)-value);
  int k=count++;
  while(k&&key[k-1]<value)''')
 sub('alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();','alternatives(s);forecast.compute(s);makeCandidates();initQ(shortlist);prepareIncoming();',2)
 sub(' static Pivot dual;RNG pivotRng', ''' forecast.method=atoi(envs("STUDY","0"));
 if(soft&&forecast.method&512){
  forecast.compute(s);makeCandidates();initQ(shortlist);prepareIncoming();
 }
 static Pivot dual;RNG pivotRng''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"forecast %.6f %d %ld %ld\n",forecast.spent,forecast.calls,iters,accepted);
 purse.reset();closeWindows();''')
 return z
def options():
 return [0,1,2,4,8,16,24,33,65,128,256,257,264,272,513,529]
def run():
 params=list(map(float,(k/'coefs.txt').read_text().split()))
 n='lkforecast';write(n,build(params));cc(n)
 arms=[n+':'+str(m)for m in options()]
 trial('lkforecast_a','five',0,arms+['judge403035776','pathlk06'],2.78,3391259)
 report(['lkforecast_a'])
if __name__=='__main__':run()

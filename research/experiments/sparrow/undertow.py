"""Estimate the attainable value of reopening a specific transition from
returns of the live search itself. Do not train on contest data."""
from workshop import *
def make(z,mode=None):
 live=mode is None
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 k='static bool retried;'
 if live:
  code='''int mode=0;
 long long wins=0,misses=0,censored=0,predictions=0,nonzero=0;
 double error=0,learned=0;'''
  sub(' propagateWindows();',' propagateWindows();water.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"undertow %ld %ld %lld %lld %lld %lld %lld %.8f %.8f\\n",iters,accepted,water.wins,water.misses,water.censored,water.predictions,water.nonzero,water.error,water.learned);purse.reset();closeWindows();''')
 else:code=f'static constexpr int mode={mode};'
 h='''struct ReturnValue{
 MODE
 double finish=0;
 float correction[505][505];
 // Prices and gain units already follow the orientation of the walk.
 double estimate(int x,int y,double base)const{
  if(!mode)return base;
  double d=correction[x][y];
  return base+(mode&16?1.6:mode&32?.42:1.)*d;
 }
 void record(int x,int y,double base,double room,bool success){
  if(!mode)return;
  float &d=correction[x][y];
  double claimed=base+d;
  double realized=(success?finish:0.)-room;
  // A failed search only says we could not recover the entire loss.
  // Do not give it credit for recovering a fixed fraction of that loss.
  TRACE
  if(!success&&(mode&4||claimed<=realized&&!(mode&8)))return;
  double step=(mode&64?.53:mode&128?.075:.24);
  if(!success)step*=mode&256?1.:.40;
  double target=success?realized:mode&8?0.:realized;
  d=clamp(d+step*clamp(target-claimed,-.52*scal,.52*scal),-.56*scal,.44*scal);
 }
} water;
'''
 sub(k,h.replace('MODE',code).replace('TRACE','''if(success){
   wins++;
   double a=(realized-base)/scal,b=(realized-claimed)/scal;
   if(!isfinite(a)||!isfinite(b)||abs(b)>100)abort();
   error+=a*a;learned+=b*b;
  }else{
   misses++;
   if(claimed>realized)censored++;
  }'''if live else '')+k)
 sub('swap(dead[i][j],dead[j][i]);','swap(dead[i][j],dead[j][i]);swap(water.correction[i][j],water.correction[j][i]);')
 sub('  if(z<low)g=k,low=z;', '''  if(water.mode&2)z=-water.estimate(x,y,-z);
  if(z<low)g=k,low=z;''')
 sub('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);','''  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);
  uint32_t savedArc=junction[u][v];
  double baseLoss=res[u]+bid[v]-(savedArc&524287)*.001*s.invQG+.000002*(savedArc>>19);''')
 sub('    reply.write(reply.record(s,h,g));','''    water.finish=gain;
    water.record(u,v,baseLoss,room,true);
    reply.write(reply.record(s,h,g));''')
 sub('     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','''     TRACE
     return water.estimate(x,y,q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001));'''.replace('TRACE','++water.predictions;water.nonzero+=water.correction[x][y]!=0;' if live else ''))
 for a,p in [('more','remain'),('backup','credit')]:
  t='if(chainStep(s,w,'+a+','+p+',price,pressure,depth-1)){'
  sub(t,t+'water.record(u,v,baseLoss,room,true);')
 sub('  }\n }\n Move inv;inv.a=m.a;', '  }\n  water.record(u,v,baseLoss,room,false);\n }\n Move inv;inv.a=m.a;')
 return z
if __name__=='__main__':
 save('undertow',safe(make(dunlin())))

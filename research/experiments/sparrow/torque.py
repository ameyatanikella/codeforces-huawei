from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,h)
 h=(d/'torque.inc').read_text()
 parts=dict(OPTIONS='int mode=0;ll updates=0,lower=0,seen=0,checks=0,inspected=0;',UPDATE='updates++;',LOWCHECK='''if((mode&32768)&&!((u+updates)%277)){
    ll best=0;
    int q=s.pos[u];
    for(int t=left;t<=right;t++){
     ll cost=0;
     for(int j=min(t,q);j<max(t,q);j++){
      int v=s.p[j];
      cost+=(t>q?1:-1)*(O[v]*PIN[u]-O[u]*PIN[v]);
     }
     best=min(best,cost);
    }
    if(val!=bill(q)+best)abort();
    lower++;
   }''',CHECK='''if((mode&32768)&&!(++seen%883)){
   if(reversed!=mirrored)abort();
   State test=s;
   auto t=test.p.begin();rotate(t+a,t+b,t+c);test.rebuild(a,c-1);
   int i=k==c?a+c-b:at;
   if(l!=test.PO[i]||p!=test.PP[i]||(i?test.p[i-1]:N)!=x||(i<N?test.p[i]:N)!=y)abort();
   checks++;
  }''')
 for q,v in parts.items():
  assert h.count(q)==1,(q,h.count(q))
  h=h.replace(q,v if live else ('static constexpr int mode='+str(m)+';')if q=='OPTIONS'else'')
 sub('static bool retried;',h+'\nstatic bool retried;')
 if live:
  sub(' propagateWindows();',' propagateWindows();torque.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''auto&pq=torque;
 fprintf(stderr,"torque %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,pq.updates,pq.lower,pq.seen,pq.checks,pq.inspected);
 purse.reset();closeWindows();''')
 sub('   if(soft&&frac>=adjustAt){','''   if(soft&&(!(iters&(torque.mode&512?65535:262143))||mirrored!=torque.reversed))torque.update(s);
   if(soft&&frac>=adjustAt){''')
 a='  if(z<low)g=k,low=z;'
 sub(a,'''  if(torque.mode&1){
   TRACE
   z-=torque.stress(x,y,s.PO[k],s.PP[k]);
  }
'''.replace('TRACE','++torque.inspected;if(torque.reversed!=mirrored)abort();'if live else '')+a)
 sub('    auto weak=[&](int x,int y){','    auto weak=[&](int x,int y,int k){')
 a='     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);'
 sub(a,'''     if(torque.mode&2)q+=torque.hypothetical(s,L,C,D,k,x,y);
'''+a)
 sub('max({weak(xi,yj),weak(xj,yk),weak(xk,yi)})','max({weak(xi,yj,i),weak(xj,yk,j),weak(xk,yi,k)})')
 return z
if __name__=='__main__':save('torque',safe(make(dunlin())))

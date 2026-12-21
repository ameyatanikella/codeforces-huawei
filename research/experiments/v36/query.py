exec(open('counter.py').read())
j=inc('unionwalk').split(' void optimize(')[0]
j=j.replace(' int count,n,r0,l0;', ''' int count,n,r0,l0;
 WindowPenalty*w=nullptr;RNG*coins0=nullptr;
 double tariff=0,fee=0,temp=0;
 void compete(double&score,int&ix,double f,int link){
  if(ix<0||temp<=0){
   if(f>score)score=f,ix=link;
   return;
  }
  if(f>score)swap(f,score),swap(ix,link);
  double d=(f-score)/temp;if(d< -37)return;
  double q=exp(d);
  if(coins0->uni()*(1.+q)<q)ix=link;
  score+=temp*log1p(q);
 }''')
j=j.replace('bool onU=lo[u]<=k&&k<=hi[u];','int du=WindowPenalty::distance(u,k),dv=WindowPenalty::distance(v,k);bool onU=du<=8;')
j=j.replace('bool onV=v!=u&&lo[v]<=k&&k<=hi[v];','bool onV=v!=u&&dv<=8;')
j=j.replace('if(g>x)x=g,px=h;', 'compete(x,px,g,h);').replace('if(g>y)y=g,py=h;', 'compete(y,py,g,h);')
j=j.replace('INV_B,px','tariff-du*w->multiplier[u]*fee,px').replace('INV_B,py','tariff-dv*w->multiplier[v]*fee,py')
j=j.replace('if(f>high)high=f,last=h;','compete(high,last,f,h);')
j+=inc('livequery')+'} joint;'
add('static void anneal(State&s,RNG&rng,double deadline',j)
add('  extension=recovery/invT;', '''  if(soft&&net.n&&!(iters&2047)&&fraction>=joint.nextTime&&fraction<joint.lastTime){
   if(joint.intervene(s,win,rng,price,pressure,invT,fraction,invDur,deadline))++accepted;
  }''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ' if(mainPass&&shortlist)joint.summary();')

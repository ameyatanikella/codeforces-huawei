from weft import *
def estuary(z):
 z=softnet(z)
 a=z.index('struct Trellis{');e=z.index('static Trellis net;',a)
 body=z[a:e]
 body=body.replace(' int n=0;\n int size=3840;', ''' int n=0;
 int size=3840;
 RNG draw{669924871137ULL};
 int mix=0,attempts=0,applied=0,records=0,permitted=0;
 double temperature=0,spent=0,changed=0,gainTotal=0;''')
 body=body.replace('  auto debt=[&](int u,int k)', '''  bool sample=soft&&temperature>0;
  double mass=-1.e50,noise=0.;
  auto debt=[&](int u,int k)''')
 i=body.index('     double val=-1e30;')
 j=body.index('     val-=from.tokens',i)
 body=body[:i]+'''     double val=-1e30;int arg=0;
     // A Boltzmann-weighted sample for each possible final job in the
     // prefix. Sample its incoming arc with its forward probability.
     for(int i=from.head;i>=0;i=u[i].next){
      double f=u[i].score+w(u[i].tail,z);
      if(!sample||val<-1.e20){
       if(f>val)val=f,arg=i;
      }else if(mix&64){
       double p=shock[draw.next()&65535];
       if(f+temperature*p>val)val=f+temperature*p,arg=i;
      }else{
       double d=f-val;
       if(d>18*temperature)val=f,arg=i;
       else if(d>=-18*temperature){
        double p=exp(d/temperature);
        if(draw.uni()*(1.+p)<p)arg=i;
        val+=temperature*log(1.+p);
       }
      }
     }
     if(sample&&(mix&128))val+=temperature*.55*shock[draw.next()&65535];
''' +body[j:]
 body=body.replace('      if(f>best)best=f,end=k,idx=q;', '''      if(!sample){
       if(f>best)best=f,end=k,idx=q;
      }else if(k+1==N||(mix&256)){
       double z=f+temperature*shock[draw.next()&65535];
       if(z>mass)mass=z,end=k,idx=q;
      }''')
 body=body.replace('   if(t.F()-s.F()-(price-1.)*(t.cost-s.cost)*INV_B>diff*rent+1.e-12)s=std::move(t);','''   double gain=t.F()-s.F()-(price-1.)*(t.cost-s.cost)*INV_B-diff*rent;
   ++permitted;
   if(gain>1.e-12||(sample&&gain>-(mix&512?3.:mix&1024?35.:10.)*temperature)){
    s=std::move(t);
   }''')
 body=body[:body.rindex('};')]+''' void temper(State&s,WindowPenalty&win,double f,double limit,double price,double fee,double heat){
  ++attempts;double t=elapsed();
  temperature=(mix&1?.48:mix&2?1.45:mix&4?2.2:.91)*heat;
  int count=mix&8?160:mix&16?1200:495;
  State x=mix&32?BEST:s;
  double rent=(mix&2048?3.2:mix&4096?.55:1.)*fee;
  int cap=mix&8192?0:8;
  solve(x,limit,max(0,n-count),price,&win,rent,cap);
  temperature=0;
  int cost=0,diff=0;
  for(int k=0;k<N;k++){
   int u=x.p[k];
   cost+=WindowPenalty::distance(u,k)*win.multiplier[u];
   diff+=s.at(s.pos[u]+1)!=x.at(k+1);
  }
  if(!cost){records+=x.F()>BEST_F;offerBest(x);}
  double gain=x.F()-s.F()-(price-1.)*(x.cost-s.cost)*INV_B-(cost-win.total)*fee;
  double bound=mix&16384?-coins[draw.next()&4095]*heat:-10.*heat;
  if(diff&&gain>bound){
   if(mix&32768)if(!validOrder(x.p,8)||x.cost>B||x.cost!=fullCost(x.p))abort();
   ++applied;changed+=diff;gainTotal+=gain;
   s=std::move(x);win.init(s);win.total=cost;
   if(cost)for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];
   tide.record(s);
  }
  spent+=elapsed()-t;
 }
 void report(){
  fprintf(stderr,"estuary %d %d %d %d %.5f %.2f %.7f\\n",attempts,permitted,applied,records,spent,changed/max(1,applied),gainTotal);
 }
};
'''
 z=z[:a]+body+z[e:]
 z=z.replace(' const double curve=0.11,',' net.mix=atoi(envs("MODE","0"));double waves=net.mix&65536?.56:.37;\n const double curve=0.11,')
 z=z.replace('   if(mainPass&&shortlist&&frac>=nextMerge','''   if(soft&&frac>=waves&&frac<.948&&net.n>8&&!BEST.p.empty()){
    waves=frac+(net.mix&131072?.018:net.mix&262144?.113:.051);
    net.temper(s,win,frac,deadline,price,pressure,1./invT);
   }
   if(mainPass&&shortlist&&frac>=nextMerge''')
 z=z.replace(' purse.reset();closeWindows();',' net.report();purse.reset();closeWindows();')
 assert 'net.temper(' in z and 'double temperature=0,spent=' in z and '++permitted;' in z
 return z
if __name__=='__main__':(b/'estuary.cpp').write_text(estuary(goshawk()))

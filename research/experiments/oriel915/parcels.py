from thin import *
def parcels(z=None):
 z=z or lean()
 z=one(z,'static bool retried;',inc('parcels')+'\nstatic bool retried;')
 z=one(z,'static bool chainStep(State&','template<bool packed=false> static bool chainStep(State&')
 z=one(z,'  int n=min(invK,nr[v]);', '''  int n=min(invK,nr[v]);
  if(packed){
   limit=min(stepK,parcels.group[parcels.id[u]].out.n);
   n=min(invK,parcels.group[parcels.id[v]].in.n);
  }''')
 z=one(z,'int tc=chronicle.moves(s,g,options,scene);','int tc=packed?0:chronicle.moves(s,g,options,scene);')
 z=one(z,'  tc=reply.entries(s,g,options,tc);','  if(!packed||(parcels.mode&2))tc=reply.entries(s,g,options,tc);')
 z=rep(z,'   int z=limit==n?(z0>>1)','   int a=min(i,j),b=max(i,j);', '''   int i=g,j=g,gap=len;
   if(t<0){
    i=options[~t].i;j=options[~t].j;
    if(packed&&(!parcels.cut(s,i)||!parcels.cut(s,j)||!parcels.cut(s,options[~t].k)))continue;
   }else{
    int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;
    if(z<limit){
     int e=packed?parcels.group[parcels.id[u]].out.list[z]:PREF[u*24+z];
     j=s.pos[e&65535];
    }else{
     int e=packed?parcels.group[parcels.id[v]].in.list[z-limit]:invQ[v][z-limit];
     i=s.pos[e&65535]+1;
    }
    if(++z0==span)z0=0,++len;
   }
   if(i==j||i==j+1)continue;
''')
 z=one(z,'   for(int side=0;side<(t<0?1:2);side++){', '''   if(packed&&t>=0){
    k0=parcels.walk(s,i,-gap);k1=parcels.walk(s,j,gap);
    if(i>j&&k0<=j)k0=j;
    if(i>j&&k1>=i)k1=i;
   }
   for(int side=0;side<(t<0?1:2);side++){''')
 z=z.replace('if(chainStep(s,w,more','if(chainStep<packed>(s,w,more').replace('if(chainStep(s,w,backup','if(chainStep<packed>(s,w,backup')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 parcels.mode=atoi(envs("MODE","1"));parcels.portion=atof(envs("PORT",".23"));
 parcels.period=atof(envs("SPAN",".052"));parcels.kept=atof(envs("KEEP",".60"));
 parcels.wobble=atof(envs("NOISE",".13"));parcels.trust0=atof(envs("TRUST",".62"));
 parcels.start=atof(envs("FROM",".27"));parcels.until=atof(envs("TO",".95"));
 double linkTemp=atof(envs("HEAT","1"));''')
 z=one(z,'    reflect+=.25;', '    parcels.active=false;reflect+=.25;')
 z=one(z,'     s=BEST;\n     if(soft)', '     parcels.active=false;s=BEST;\n     if(soft)')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&parcels.mode)parcels.epoch(s,frac,rng);else parcels.active=false;
   if(parcels.active)invT/=linkTemp;''')
 z=one(z,'  if(shortlist && int(rng.s>>60)<15){', '''  if(parcels.active){
   if(!parcels.ask(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
  }else if(shortlist && int(rng.s>>60)<15){''')
 z=one(z,'     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     if(parcels.active?chainStep<true>(s,win,m,d+coin,price,pressure,prevDepth):chainStep<false>(s,win,m,d+coin,price,pressure,prevDepth)){''')
 z=one(z,'    if(!m.type&&int(rng.s>>50&15)<liftR','    if(!parcels.active&&!m.type&&int(rng.s>>50&15)<liftR')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"parcel %ld %ld %ld\\n",parcels.calls,parcels.touch,parcels.batches);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':build('parcels',trial(parcels()))

exec(open("post36base.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('relay').replace('  inv=s.invQG*.001;','  if(!ver)inv=s.invQG*.001;'))
rep('  int m=units;\n  Line*x=front', '''  int m=units,nlev=0;
  Line*x=front''')
rep('   swap(x,y);\n  }\n  calls++;','''   relay.lens[nlev++]=n;
   swap(x,y);
  }
  relay.log(s,l,r,m,rev,nlev,route,job);
  calls++;''')
rep('   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);','''   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);
   relay.take(s);''')
rep('w.calls,w.objects,w.length,w.joined,w.won','w.calls,w.relay.visits,w.relay.meets,w.relay.aliases,w.relay.rewards')

    if(tw.total){
     ++probes;
     Move z;
     RNG independent(1831ULL+it+5000ULL*run);
     if(slide(tracked,tw,independent,z,.0002,1.1,1.e-5,2,6,1.2)){
      ++passed;
      assert(z.a>=0&&z.a<z.b&&z.b<=z.c&&z.c<N);
      State test=tracked;
      applyMove(test,z);
      State rebuilt;rebuilt.init(test.p);
      assert(test.cost==rebuilt.cost&&test.Gi==rebuilt.Gi&&test.Ei==rebuilt.Ei);
      int cost=0,mx=0;bool better=false;
      for(int j=0;j<N;j++){
       int u=test.p[j],d=tw.distance(u,j);
       for(int next:succ[u])assert(j<test.pos[next]);
       cost+=d*tw.multiplier[u];mx=max(mx,d);
       if(tw.D[tracked.pos[u]]&&d<=1&&tracked.pos[u]!=j)better=true;
      }
      assert(better);
      int change=tw.delta(tracked,z,tw.before(z),[](int){return false;});
      assert(change==(mx>8?tw.forbidden:cost-tw.total));
     }
    }

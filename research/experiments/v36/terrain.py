exec(open("post36base.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc("terrain").replace('int by[M];Mask mask[M];','Mask mask[M];').replace('by[i]=k;','').replace('int failure=0;','').replace('failure+=fee[k+1]!=fee[k];',''))
rep('   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);','   terrain(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);')
rep('printf("%lld %lld %lld %lld %lld",w.calls,w.objects,w.length,w.joined,w.won);','printf("%lld %lld %lld %lld %lld %lld %lld",w.calls,w.tryCount,w.checked,w.feasible,w.histories,w.won,w.depthscore);')

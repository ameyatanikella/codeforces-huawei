exec(open('casetime.py').read())
wordCount=8
exec(open('widen.py').read())
rep(' struct Back{short father,job;};',' struct Back{short father,job,stop;};')
rep('   while(j<r&&!brk[j-1])++j;','')
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('wingExtra'))
add('  prepare(s,rng,l,r,rev);', '  directions(s,rng,l,r,rev);')
rep('  int n=1,best=-1,ix=0;', '  int n=1,best=-1,end0=0;')
rep('   Mask suffix=prefix(m).without(prefix(k+1));','')
cut('    if(expires==at)choices={},choices.mark(w);','   visits+=n;',inc('wingMove'))
cut('    int j=n++;auto&c=pool[a];int i=c.job;auto&z=job[i];auto&t=y[j];t=x[c.src];',' void apply(State&s,RNG&rng,double stop){',inc('wingEnd'))
# With 1+ free departures per start the pool is bounded by a separate per-row limit.
s=s.replace('W*M]', 'W*M*3]')
rep('      }else tab[b]=generation,loc[b]=idx=num++;','      }else{if(num>=W*M*3)continue;tab[b]=generation,loc[b]=idx=num++;}')

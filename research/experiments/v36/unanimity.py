exec(open('views.py').read())
cut('static constexpr int P=32;', ' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){', inc('unanimity'))
cut('  int m=units;Heads*vx=', '  Line*x=front', '  int m=units;intersect(rng,m,rev);\n')
cut('    Mask group=vx[j].offered;', '    int base=heads.first();','    Mask choices=wide0==2?a:(heads|job[v].pref)&a;\n')
rep('    if(expires==at)choices={},choices.mark(w);', '''    if(wide0)choices=choices&permitted[base];
    if(expires==at)choices={},choices.mark(w);''')
rep('     int i=choices.pop();auto&z=job[i];','     attempted++;int i=choices.pop();auto&z=job[i];')
rep('     fit+=direct*int(group.has(i))+structural*known[v][i]+slots*placement[at][i];', '''     int src=job[v].last,dst=z.from;
     fit+=bonus*(rev?net.rate[dst][src]:net.rate[src][dst])+slots*net.likely[rev?r-1-at:l+at][dst];''')
rep('    advance(vy[j],vx[c.src],t.rem,i,m);','')
rep('swap(x,y);swap(vx,vy);','swap(x,y);')
rep('w.calls,w.objects,w.length,w.joined,w.won','w.calls,w.cutCount,w.support,w.attempted,w.won')

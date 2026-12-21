"""Extract the v36d regional optimizer, preserving its code and input prices."""
exec(open('v37base.py').read())
# Retain the snapshot readers shared with the old post-search evaluation.
reader=Path('post36base.py').read_text()
exec(reader[reader.index("rep('int main()"):reader.index("rep(' int width")])
exec(open('cabinetread.py').read())
loadSnapshot()
# The prior cabinet stored its unused Survival::live after n and last.
# Consume the entire field to align the remaining packed tables.
rep('pull(&memory0,sizeof memory0);pull(res,sizeof res);','pull(&memory0,sizeof memory0);int lastLive[505];pull(lastLive,sizeof lastLive);pull(res,sizeof res);')
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',' long long calls=0,objects=0,length=0,joined=0,won=0;')
add('  prepare(s,rng,l,r,rev);','  calls++;length+=r-l;')
add('  Line*x=front,*y=after;','  objects+=units;')
add('   // Reduce the label set by approximate score quantiles. Bounds and','   joined+=num;')
rep('if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),++won;')

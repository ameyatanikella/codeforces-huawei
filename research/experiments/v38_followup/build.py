"""Generate follow-up candidates from the verified earlier submission."""
from pathlib import Path
import sys,hashlib,re
here=Path(__file__).resolve().parent
root=here.parents[2]
sys.path.insert(0,str(here.parent/'v38_reconnect'))
import build as base
from packseq import solve
out=root/'bin/v38_reconnect'
original=(root/'research/sources/former_names/solver_v38_original.cpp').read_text()
assert hashlib.sha256(original.encode()).hexdigest()=='30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079'
assert hashlib.sha256((root/'versions/compact/v38_original.cpp').read_bytes()).hexdigest()=='6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5'
rep=base.rep
def generate(arg):
    tag,*flags=arg.split(':')
    base.src=original
    if 'quick' in flags:rep('chance=8, GRate','chance=4, GRate')
    if 'miss' in flags:
        # A close miss in a fan is eligible for the ordinary repair gate.
        rep('double th=1/invT,best=0;', 'double th=1/invT,best=(a&8)?-0.0015:0;')
        rep('m.dGi=dg;m.dEi=dr;\n   break;', 'm.dGi=dg;m.dEi=dr;\n   if(z>0)break;')
    if 'fast' in flags:
        # Check the shorter block first so that forbidden long jumps fail sooner.
        rep('  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;', '''  // Evaluate the shorter run first. It moves farther and often fails early.
  if(b-a>c+1-b){
   if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))return forbidden;
  }else if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;''')
        rep('   int p=w.delta(s,h,d,no);', '''   // The old charge was removed up front. Every remaining term
   // is nonnegative, so the final rejection test is safe on a partial sum.
   int p=w.delta(s,h,d,[&](int t){return rem<=pressure*t+bound;});''')
    if 'checked' in flags:
        rep(' if(!n||!f)return false;', ''' // The retained and moved jobs partition the traversed interval.
 if(!n||f<=0||f>c-a)return false;''')
    if 'income' in flags:
        rep('static int invK,invQ[505][12],nr[505];','static int invK,invQ[505][12],nr[505],origQ[505][12];')
        rep('  nr[v]=n;', '''  nr[v]=n;copy_n(invQ[v],n,origQ[v]);''')
        rep('// Each recursion level applies', '''// Refresh incoming repair choices as the displaced successor changes.
static void incoming(const State&s,int v){
 double rank[12],unit=.001+38*min(.01,s.invQG);
 int j=s.pos[v];
 for(int k=0;k<nr[v];k++){
  int u=origQ[v][k],i=s.pos[u],h=s.at(i+1);
  int d=min(WindowPenalty::distance(u,j-(i<j)),WindowPenalty::distance(v,i+(i<j)));
  double price=h<0?0:sv(u,h)*s.invQG-.002*rv(u,h)-bid[h]-res[u];
  double z=weight[u][v]-alpha*res[u]-.60*price-unit*(.11*min(d,9)+.29*abs(i-j)/N+2*(i+1==j));
  int t=k;
  while(t&&rank[t-1]<z)rank[t]=rank[t-1],invQ[v][t]=invQ[v][t-1],t--;
  rank[t]=z;invQ[v][t]=u;
 }
}
// Each recursion level applies''')
        rep('     rerank(s,u);','     incoming(s,u);incoming(s,(u+1)%N);\n     rerank(s,u);')
    if 'stats' in flags:base.stats()
    if 'release' in flags:
        rep('Routing v38.', 'Routing v38b.')
        (out/(tag+'_readable.cpp')).write_text(base.src)
        source=solve(base.src,goal=64400)
        # Keep complete conditionals on the same line in the packed code.
        i=source.rindex('\n#define ')
        last,body=source[i+1:].split('\n',1)
        rows=[source[:i],last]
        tail=' '.join(body.splitlines())
        while len(tail)>3400:
            k=tail.rfind('}',0,3400)+1
            while k and tail[k:].lstrip().startswith('else'):
                k=tail.rfind('}',0,k-1)+1
            assert k
            rows.append(tail[:k])
            tail=tail[k:].lstrip()
        source='\n'.join(rows+[tail])+'\n'
        source=re.sub(r'^(\w+[^;{}\n]{0,90}\bZd;)(?=\w)',r'\1\n',source,flags=re.M)
        assert len(source.encode())+source.count('\n')<=65536
    else:source=base.src
    (out/(tag+'.cpp')).write_text(source)
if __name__=='__main__':
    for arg in sys.argv[1:]:generate(arg)

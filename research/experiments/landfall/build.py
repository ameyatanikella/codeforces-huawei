from pathlib import Path
import hashlib,sys
d=Path(__file__).parent
base=Path('research/sources/former_names/solver_tempo.cpp').read_text()
assert hashlib.sha256((d/'tempo_402752446.cpp').read_bytes()).hexdigest()=='463b5191d0b2a78a8560ad1b34f0f515c1b2b68dcf3dd1801c72d02ad5a05dae'
def replace(s,old,new):
 assert s.count(old)==1,old
 return s.replace(old,new)
endpt='''   // Keep the final legal walk before switching to the incumbent.
   // solve() needs the row at n for the incumbent, even at capacity.
   if(net.n&&cur.p!=BEST.p&&cur.cost<=B&&validOrder(cur.p)){
    if(net.n==net.size)--net.n;
    copy_n(cur.p.data(),N,net.p[net.n++]);
   }
'''
def endpoint(s):
 hook='   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n'
 return replace(s,hook,hook+endpt)
def save(label,s):
 p=Path('bin/stride',label+'.cpp')
 if p.exists():assert p.read_text()==s
 else:p.write_text(s)
if __name__=='__main__':save('landfall',endpoint(base))

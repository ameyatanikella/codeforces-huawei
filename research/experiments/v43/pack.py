"""Build a standalone compact solver using the locked original v38 as its only parent."""
from front import base,change,root,here
import sys,hashlib,difflib
import transport,entropy,price,alt,pop
sys.path.insert(0,str(here.parent/'v36'))
from packseq import solve
dest=root/'bin/v43_study'
assert hashlib.sha256(base.encode()).hexdigest()=='30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079'
assert hashlib.sha256((root/'versions/compact/v38_original.cpp').read_bytes()).hexdigest()=='6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5'
def build(plan):
    if plan=='pop': s=pop.make(base,{})
    elif plan=='price':s=price.transform(base,.62,.42,.145)
    elif plan=='light':s=price.transform(base,.26,0,.24)
    elif plan=='equal':s=alt.transform(base,dict(equal=1,depth=9,width=4,every=4096))
    elif plan=='parcel':s=alt.transform(base,{})
    elif plan=='relay':s=price.transform(alt.transform(base,dict(equal=1,depth=7)),.4,.42,.145)
    elif plan=='entropy':s=entropy.transform(base,{})
    elif plan=='bids':s=entropy.transform(base,dict(temp=.045,amount=.8,lock=.05,alive=.08,live=.22,anchor=.2,step=.25))
    elif plan=='warm':s=entropy.transform(base,dict(temp=.12,amount=.42,lock=.28,alive=-.07,live=.65,anchor=.5,step=.2))
    elif plan=='balance':s=transport.transform(base,{})
    elif plan=='broad':s=transport.transform(base,dict(live=.7,anchor=.25,step=.175,temp=.31,damp=.66))
    elif plan=='sharp':s=transport.transform(base,dict(live=.35,anchor=.7,step=.22,temp=.105,damp=.90))
    else: raise ValueError(plan)
    s=s.replace('Routing v38.', 'Routing v43.')
    assert 'fprintf(stderr' not in s
    return s

def publish(name,plan):
    src=build(plan)
    (dest/(name+'_readable.cpp')).write_text(src)
    packed=solve(src,goal=64400)
    end=packed.index('\n',packed.rindex('\n#define ')+1)+1
    head,tail=packed[:end],' '.join(packed[end:].splitlines())
    lines=[]
    while len(tail)>3400:
        i=tail.rfind('}',0,3400)+1
        while i and tail[i:].lstrip().startswith('else'):
            i=tail.rfind('}',0,i-1)+1
        assert i
        lines.append(tail[:i])
        tail=tail[i:].lstrip()
    packed=head+'\n'.join(lines+[tail])+'\n'
    assert len(packed.encode())+packed.count('\n')<=65536
    (dest/(name+'.cpp')).write_text(packed)
    print('wrapped',name,len(packed),packed.count('\n'),len(packed)+packed.count('\n'))
if __name__=='__main__':
    for pair in sys.argv[1:]:publish(*pair.split(':'))

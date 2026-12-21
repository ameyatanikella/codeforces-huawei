from statistics15 import *
import random
def summary(name,base='v14',bs=5000):
 data=collections.defaultdict(lambda:collections.defaultdict(dict))
 for r in get(name):
    k=(r['suite'],r['file']);data[r['solver']][k][r['seed']]=float(r['points'])
 for arm in data:
    if arm==base:continue
    assert data[arm].keys()==data[base].keys()
    g=collections.defaultdict(list)
    for k,v in data[arm].items():
        ref=data[base][k]
        assert v.keys()==ref.keys()
        x=st.mean(ref.values());y=st.mean(v.values());g[k[0]].append((x,y-x))
    def rel(p):return 100*sum(y for x,y in p)/sum(x for x,y in p)
    values=sum(g.values(),[])
    rng=random.Random(42015)
    out=sorted(rel([rng.choice(group) for group in g.values() for _ in group]) for i in range(bs))
    print('%s %s n=%d gain=%+.4f [%.4f, %.4f] %s win=%d'%(name,arm,len(values),rel(values),out[int(.025*bs)],out[int(.975*bs)],' '.join('%s %+.4f'%(q,rel(ls)) for q,ls in sorted(g.items())),sum(y>1.e-9 for x,y in values)))
if __name__=='__main__':
 import sys
 for name in sys.argv[1:]:summary(name)

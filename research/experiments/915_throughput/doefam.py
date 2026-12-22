import sys
from doefit import *
R=read(sys.argv[1].split(','));by=collections.defaultdict(list)
for r in R:by[r[0]].append(r)
fam=collections.defaultdict(list)
for c,v in by.items():
    m=sum(r[2] for r in v)/len(v)
    for r in v:fam[r[1]].append((r[2]-m,r[3]))
want=sys.argv[2].split(',') if len(sys.argv)>2 else 'p06,p23,p10,p03,p14,p04,p17,p16,p22,p15'.split(',')
for f in want:
    v=fam[f];s=(sum(e*e for e,_ in v)/len(v))**.5;t=[]
    for k,n in enumerate(names):
        zz=sum(z[k]**2 for _,z in v);b=sum(e*z[k] for e,z in v)/zz;t.append((b/(s/zz**.5),n,b))
    t.sort(key=lambda x:-abs(x[0]));print(f,'n%d'%len(v),'mean t2 %.2f |'%(sum(x[0]**2 for x in t)/len(t)),' '.join(f'{n}{"+" if b>0 else "-"}{abs(b):.3f}(t{abs(a):.1f})' for a,n,b in t[:8]))
# pooled t for the main ones per family
print();main=['rstr','factor','initprice','live','curve','fade','pmask','kept','term','extra']
print('slope by family'.ljust(12),' '.join(m.rjust(9) for m in main))
for f in sorted(fam):
    v=fam[f];print(f.ljust(12),' '.join(('%+.3f'%(sum(e*z[names.index(m)] for e,z in v)/max(1,sum(z[names.index(m)]**2 for _,z in v)))).rjust(9) for m in main))

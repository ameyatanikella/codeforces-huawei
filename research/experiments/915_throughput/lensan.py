import csv,collections,statistics as st,itertools,sys
d=collections.defaultdict(lambda:collections.defaultdict(list))
for fn in sys.argv[1:]:
    for r in csv.DictReader(open(fn)): d[(fn,r['case'])][float(r['len'])].append(float(r['points']))
def emax(x,k):
    # exact expectation of max of k draws without replacement
    x=sorted(x);n=len(x);k=min(k,n)
    from math import comb
    return sum(v*comb(i,k-1) for i,v in enumerate(x) if i>=k-1)/comb(n,k)
full=[c for c in d if len(d[c])==5 and len(d[c][1.0])==4]
nf=len(set(f for f,_ in full)) or 1
print('cases',len(full))
print('len mean-vs-1x  sd  E[best of K]-1x (K=1/len)')
for l in (.06,.12,.25,.5):
    k=round(1/l)
    print(l,f"{sum(st.mean(d[c][l])-st.mean(d[c][1.0]) for c in full)/nf:+.3f}",f"{st.mean(st.stdev(d[c][l]) for c in full):.4f}",f"{sum(emax(d[c][l],k)-st.mean(d[c][1.0]) for c in full)/nf:+.3f}", 'bestof8',f"{sum(max(d[c][l])-st.mean(d[c][1.0]) for c in full)/nf:+.3f}")
print('best of 4 x 1.0',f"{sum(max(d[c][1.0])-st.mean(d[c][1.0]) for c in full)/nf:+.3f}")
for c in full: print(c[1],' '.join(f"{l}:{st.mean(d[c][l])-st.mean(d[c][1.0]):+.3f}/{st.stdev(d[c][l]):.3f}" for l in (.06,.12,.25,.5)), f"sd1 {st.stdev(d[c][1.0]):.3f}")

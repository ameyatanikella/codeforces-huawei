import collections,sys,csv,statistics as st
T=collections.defaultdict(dict)
for r in csv.DictReader(open(sys.argv[1])):T[r['family'],r['file']][r['arm']]=float(r['points'])
A=sorted(set(x for g in T.values() for x in g if x.startswith('lab')))
worst=sorted((st.mean(g[a]for a in A)-g['v25'],k,g['v25'],max(g[a] for a in A),min(g[a] for a in A))for k,g in T.items() if len(g)==len(A)+2)
for a,b,c,d,e in worst[:3]+worst[-3:]:print(b,*(round(x,4)for x in (a,c,d,e)))

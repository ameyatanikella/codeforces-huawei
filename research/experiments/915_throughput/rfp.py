import csv,collections,statistics as st,sys,os
# paired differences against arm F on the riffle cases, pooling several result files
d=collections.defaultdict(dict);arms=[]
for f in sys.argv[2:]:
    if os.path.exists(f+'.csv'):
        for c,a,s,y in csv.reader(open(f+'.csv')):
            if a not in arms:arms.append(a)
            if float(y)>0:d[c,s][a]=float(y)
R=sys.argv[1]
for a in arms:
    if a==R:continue
    o=[]
    for p in ('p10','p23','p'):
        x=[v[a]-v[R] for (c,s),v in d.items() if p in c and a in v and R in v]
        if len(x)>2:o.append('%s n%d %+.4f ± %.4f'%({'p':'both'}.get(p,p),len(x),st.mean(x),st.stdev(x)/len(x)**.5))
    print(a.ljust(4),' | '.join(o))

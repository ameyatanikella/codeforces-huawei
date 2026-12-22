import csv,collections,statistics as st,sys,re
# paired differences against arm A for each test family: tgp.py CSV REF
d=collections.defaultdict(dict);arms=[]
for f in sys.argv[1].split(','):
    for c,a,s,y in csv.reader(open(f+'.csv')):
        if a not in arms:arms.append(a)
        if float(y)>0:d[c,s][a]=float(y)
R=sys.argv[2]
for a in arms:
    if a==R:continue
    T=collections.defaultdict(list)
    for (c,s),v in d.items():
        if a in v and R in v:T[re.search(r'p\d\d',c)[0]].append(v[a]-v[R])
    print(a,' '.join('%s %+.3f(n%d)'%(p,st.mean(x),len(x)) for p,x in sorted(T.items())),'| sum of families %+.3f'%sum(st.mean(x) for x in T.values()))

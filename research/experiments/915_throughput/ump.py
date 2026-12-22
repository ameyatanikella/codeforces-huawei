import csv,collections,statistics as st,sys
# paired differences against the first arm, by case group: ump.py CSV [REF]
d=collections.defaultdict(dict);arms=[]
for f in sys.argv[1].split(','):
    for c,a,s,y in csv.reader(open(f+'.csv')):
        if a not in arms:arms.append(a)
        if float(y)>0:d[c,s][a]=float(y)
        else:print('INVALID',c,a,s)
R=sys.argv[2] if len(sys.argv)>2 else arms[0]
def grp(c):return 'p10' if 'p10' in c else 'p23' if 'p23' in c else 'other'
for a in arms:
    if a==R:continue
    o=[]
    for g in ('p10','p23','other','all'):
        x=[v[a]-v[R] for (c,s),v in d.items() if a in v and R in v and (g=='all' or grp(c)==g)]
        if len(x)>2:o.append('%s n%d %+.4f±%.4f'%(g,len(x),st.mean(x),st.stdev(x)/len(x)**.5))
    print(a.ljust(5),' | '.join(o))

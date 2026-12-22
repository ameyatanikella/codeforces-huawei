import csv,collections,statistics as st,sys
f=sys.argv[1];ref=sys.argv[2]
d=collections.defaultdict(lambda:collections.defaultdict(list));arms=[]
for c,a,s,y in csv.reader(open(f)):
    d[c][a].append(float(y))
    if a not in arms:arms.append(a)
S=collections.defaultdict(list)
for c in sorted(d):
    if not d[c][ref]:continue
    m=st.mean(d[c][ref]);print(c[:12],f'{ref} %.3f (n %d sd %.3f best %+.3f)'%(m,len(d[c][ref]),st.stdev(d[c][ref]) if len(d[c][ref])>1 else 0,max(d[c][ref])-m),' '.join(f'| {a} '+' '.join('%+.3f'%(y-m) for y in d[c][a]) for a in arms if a!=ref and d[c][a]))
    for a in arms:S[a]+=[y-m for y in d[c][a]]
print({a:(round(st.mean(v),3),len(v)) for a,v in S.items() if v})

import csv,collections,statistics as st,math,sys,itertools
D=collections.defaultdict(lambda:collections.defaultdict(dict))
for r in csv.DictReader(open(sys.argv[1])):
    a,s=r['arm'].rsplit('_',1);D[r['case'][:3]][int(r['case'][5:7])].setdefault(a,[]).append(float(r['points']))
A=sorted({a for f in D.values() for c in f.values() for a in c},key=lambda x:float(x[1:]));B='f1'
fam=sorted(f for f in D if len(D[f])==4 and all(len(D[f][s].get(a,[]))==2 for s in D[f] for a in A))
print('families complete',len(fam))
g={f:{a:[st.mean(D[f][s][a])-st.mean(D[f][s][B]) for s in range(4)] for a in A} for f in fam}
print('global diff/25:',{a:'%+.3f±%.3f'%(25*st.mean(st.mean(g[f][a]) for f in fam),25*st.stdev([st.mean(g[f][a]) for f in fam])/math.sqrt(len(fam))) for a in A})
print('| family | '+' | '.join(A)+' |')
for f in fam:
    if max(abs(st.mean(g[f][a])) for a in A)>.012:print('|',f,'|',' | '.join('%+.3f'%st.mean(g[f][a]) for a in A),'|')
tot=[]
for tr in itertools.combinations(range(4),2):
    te=[s for s in range(4) if s not in tr];x=[]
    for f in fam:
        b=max(A,key=lambda a:st.mean(g[f][a][s] for s in tr));x.append(st.mean(g[f][b][s] for s in te))
    tot.append(25*st.mean(x))
print('per-family choice, scored on held-out siblings: %+.3f per 25 (splits %s)'%(st.mean(tot),' '.join('%+.2f'%t for t in tot)))

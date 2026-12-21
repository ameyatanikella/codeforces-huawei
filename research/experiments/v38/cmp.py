import json,sys,collections,random,statistics as st,re
res=json.load(open(sys.argv[1]+'/res.json'));base=sys.argv[2]
sc=collections.defaultdict(dict);wl=collections.defaultdict(list)
for n,a,p,w in res: sc[n][a]=p; wl[a].append(w)
arms=sorted({a for n,a,p,w in res})
fam=lambda n: n.split('_')[0]
print('|arm|total/25|diff vs %s per 25|95%% CI (family bootstrap)|W/L/T|max wall|'%base)
print('|---|---:|---:|---:|---:|---:|')
names=sorted(sc)
for a in arms:
    tot=sum(sc[n][a] for n in names)*25/len(names)
    if a==base:
        print(f'|{a}|{tot:.4f}|—|—|—|{max(wl[a]):.2f}|');continue
    d={n:sc[n][a]-sc[n][base] for n in names}
    fams=collections.defaultdict(list)
    for n in names: fams[fam(n)].append(d[n])
    fm={f:sum(v)/len(v) for f,v in fams.items()}
    mean=sum(fm.values())*25/len(fm)
    rng=random.Random(1);bs=[]
    keys=list(fm)
    for _ in range(4000):
        s=[fm[rng.choice(keys)] for _ in keys];bs.append(sum(s)*25/len(s))
    bs.sort()
    w=sum(1 for v in d.values() if v>1e-9);l=sum(1 for v in d.values() if v<-1e-9)
    print(f'|{a}|{tot:.4f}|{mean:+.4f}|{bs[100]:+.4f} to {bs[3899]:+.4f}|{w}/{l}/{len(d)-w-l}|{max(wl[a]):.2f}|')

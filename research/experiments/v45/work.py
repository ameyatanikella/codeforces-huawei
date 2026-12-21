from panel import *
def study(tag):
    stats=collections.defaultdict(dict)
    manifest=json.loads((b/tag/'manifest.json').read_text())
    for r in csv.DictReader((d/(tag+'.csv')).open()):
        if not r['chains'] or int(r['chains'])==0 or int(r['name'].split('_N')[1])<150:continue
        a=r['arm'];name=r['name'];idx=manifest['arms'].index(a)
        stats[a][name]=[int(r[k]) for k in ('chains','steps','accepted')]
        log=(b/tag/(name+f'.{idx}.log')).read_text()
        m=re.search('roots (.*)',log)
        if m:stats[a][name]+=list(map(float,m[1].split()))
    baseline=stats.get('counter') or list(stats.values())[0]
    print('arm n chain_m steps_m acc_k root_m rescue_k changed_m %calls %steps %acc %root %rescue')
    for a,q in stats.items():
        qs=sorted(set(q)&set(baseline))
        avg=[st.mean(e) for e in zip(*(q[k]for k in qs))]
        r=[100*st.mean(q[k][i]/baseline[k][i] for k in qs) for i in range(min(5,len(avg)))]
        print(a,len(qs),*(round(x/u,3)for x,u in zip(avg,[1e6,1e6,1e3,1e6,1e3,1e6])),*(round(x,1)for x in r))
if __name__=='__main__':
    for a in sys.argv[1:]:study(a)

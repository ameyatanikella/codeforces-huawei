from panel import *
def diag(tag):
    rows=collections.defaultdict(list)
    for log in sorted((b/tag).glob('*.4.log')):
        n=int(log.name.split('_N')[1].split('.')[0])
        if n<100:continue
        snaps=[list(map(float,l.split()[1:]))for l in log.read_text().splitlines() if l.startswith('snap ')]
        score=float([l.split()[1] for l in log.read_text().splitlines() if l.startswith('end ')][0])
        for a,c in zip(snaps,snaps[1:]):
            if a[0]%2!=0:continue
            _,it,acc,chain,starts,closed,dups,obs,*_=[y-x for x,y in zip(a,c)]
            rows[int(c[0])].append([it/1e6,acc/it*100,chain,closed/max(1,starts)*100,dups/max(1,obs)*100,c[12],c[15],c[16]/n*100,c[18]/n*100,c[20]/n*100,(c[8]-c[9])*25,(score-c[8])*25])
    print('pct Msteps acc% chaincalls closed% duplicates% temp violations changes% pref% persistent% toBest toEnd')
    for k,v in rows.items(): print(k*5,' '.join('%.3f'%st.mean(s) for s in zip(*v)))
if __name__=='__main__':diag(sys.argv[1])

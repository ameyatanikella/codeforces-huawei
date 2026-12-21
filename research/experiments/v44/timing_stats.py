from panel import *
def analyse(tag,idx):
 data=collections.defaultdict(list)
 for p in sorted((b/tag).glob(f'*.{idx}.log')):
    if int(p.name.split('_N')[1].split('.')[0])<150:continue
    groups=collections.defaultdict(list)
    for line in p.read_text().splitlines():
        k,*z=line.split()
        if k not in ('time','prop','len','work'):continue
        groups[k].append(list(map(int,z)))
    for k,v in groups.items():data[k].append(v)
 if not data:return
 def total(k):
    return [[sum(s) for s in zip(*t)] for t in zip(*data[k])]
 t=total('time');den=t[0][1]+t[1][1]
 print(tag,len(data['time']),'cases')
 for (_,ns,n),m in zip(t,['inner','housekeeping','propose','chain','window(all)','turn(all)']):
    print(m,f'{100*ns/den:.1f}% {ns/max(n,1):.1f} ns per sampling call')
 print('proposals (M) | propose% chain% closed% rejectD% rejectWindow% accept%')
 for q,c in zip(total('prop'),['','fan','quick','heat','braid','general']):
    if q[0]:print(c,round(q[0]/1e6,2),*[round(100*e/q[0],3) for e in q[1:7]])
 n,l=total('len');print('turns by length',*[round(x*100/sum(n),2) for x in n])
 print('mean length',sum(l)/sum(n),'mean over 100',sum(l[10:])/max(1,sum(n[10:])))
 for idx,(n,legal,closed,checks)in enumerate(zip(*total('work'))):
    if n:print(idx,round(n/1e6,3),round(legal/n,3),round(closed/n,3),round(checks/n,3))
if __name__=='__main__':analyse(*sys.argv[1:3])

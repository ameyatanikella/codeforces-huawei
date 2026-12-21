import csv,collections,statistics as st
d=collections.defaultdict(lambda: collections.defaultdict(list))
for r in csv.DictReader(open('headroom.csv')): d[r['file']][r['tl']].append(float(r['points']))
acc=collections.defaultdict(list)
for f,v in sorted(d.items()):
    b=st.mean(v['2.0']); row='%-16s 2s=%.3f seed-sd %.2f%% best-of-3 %+.2f%%'%(f,b,100*st.stdev(v['2.0'])/b,100*(max(v['2.0'])/b-1))
    for k in ('32','128'):
        if k in v: x=100*(st.mean(v[k])/b-1); acc[k].append(x); row+='  %4ss %+.2f%%'%(k,x)
    print(row)
for k,x in acc.items(): print('mean %ss: %+.3f%% over %d instances'%(k,st.mean(x),len(x)))

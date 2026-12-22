import csv,collections,sys,re
d=collections.defaultdict(dict)
for f in sys.argv[1:]:
    for c,v,s,y in csv.reader(open(f)):
        if float(y)>0:d[c.split('/')[-1],s][v]=float(y)
vs=[];[vs.append(v) for q in d.values() for v in q if v not in vs and v!='memo915crowd']
ks=collections.OrderedDict()
for (c,s) in sorted(d):ks.setdefault(re.split('_s\\d',c)[0],[]).append((c,s))
print('kind'.ljust(10),'level'.rjust(6),' '.join(v[:12].rjust(13) for v in vs));T=collections.defaultdict(list)
for k,q in ks.items():
    lv=[d[x]['memo915crowd'] for x in q if 'memo915crowd' in d[x]]
    if not lv:continue
    row=[]
    for v in vs:
        z=[d[x][v]-d[x]['memo915crowd'] for x in q if v in d[x] and 'memo915crowd' in d[x]]
        if len(z)>1:m=sum(z)/len(z);se=(sum((a-m)**2 for a in z)/(len(z)-1)/len(z))**.5;row.append(f'{m:+.3f}±{se:.3f}');T[v].append(m)
        else:row.append('')
    print(k.ljust(10),f'{sum(lv)/len(lv):6.2f}',' '.join(r.rjust(13) for r in row))
print('mean'.ljust(17),' '.join((f'{sum(T[v])/len(T[v]):+.3f}' if T[v] else '').rjust(13) for v in vs))

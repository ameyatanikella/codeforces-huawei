from panel import *
aliases={'mr101':['frontier:64'],'mr102':['retention:2'],'mr84':['ferry:16'],'mr86':['ferry:3'],'mr96':['beacon:4'],'mr92':['retention:128'],'mr103':['frontierN:0'],'mr36':['learn:128'],'mr37':['learnN:128'],'mr57':['r4raw'],'mr58':['fieldN:0'],'mr65':['compass:0'],'mr69':['compassN:0']}
lookup={name:key for key,vals in aliases.items()for name in vals}
def compare(tags,include=(),ctl='kagu,kagu:r,dunlin,dunlin:r,mr36,mr37,r4raw'):
 rows=defaultdict(list);refs=ctl.split(',')
 for tag in tags:
  seen=read(tag);n=max(len(a)for a in seen.values())
  for label,d in seen.items():
   if len(d)<n:continue
   base=[float(d[k]['points'])for k in refs if k in d]
   if len(base)<4:continue
   center=st.mean(base)
   for k,p in d.items():
    name=lookup.get(k,k)
    if include and name not in include:continue
    if ':r' in name or '@' in name:continue
    rows[name].append((tag,label,25*(float(p['points'])-center)))
 report=[]
 for name,tuples in rows.items():
  case=defaultdict(list)
  for t,c,d in tuples:case[c].append(d)
  x=list(map(st.mean,case.values()));n=len(x)
  if n<2:continue
  m=st.mean(x);se=st.stdev(x)/n**.5
  w=sum(d>.00001 for d in x)
  report.append((m-1.1*se, f'{name:18s} {n:4d} {m:+.3f} {se:.3f} {w:3d} {n-w:3d} {st.median(x):+.3f}'))
 print('solver n delta SE W L med vs',ctl)
 for _,r in sorted(report,reverse=True):print(r)
if __name__=='__main__':compare(sys.argv[1:],ctl=os.getenv('REF','kagu,kagu:r,dunlin,dunlin:r,mr36,mr37,r4raw'))

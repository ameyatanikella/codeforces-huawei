import csv,collections as co,statistics as st
d=co.defaultdict(list)
for q in csv.DictReader(open("movement.csv")):q.pop("file");d[int(q["b"])].append({k:float(v)for k,v in q.items()})
print("decile n change lag8 active new/change reversal/change displacement clipped at 12 jump stay/change final/change other/change other/new")
for b,v in sorted(d.items()):
 def m(k):return st.mean(x[k]for x in v)
 z=max(1.e-7,m("current"))
 print(b,len(v),*[round(x,4)for x in [z,m("lag"),m("active"),m("new")/z,m("reverse")/z,m("motion"),m("jump"),m("fixed")/z,m("survive")/z,m("toOther")/z,m("close")/max(1.e-7,m("new"))]])

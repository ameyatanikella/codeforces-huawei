import csv,sys,statistics as st
D={}
for row in csv.DictReader(open(sys.argv[1])):
    D.setdefault(row['arm'],{})[row['family'],row['instance'],row['seed']]=float(row['points']),int(row['iters'])
B=D[sys.argv[2]]
for a,Z in sorted(D.items()):
 def calc(keys):
    d=[Z[k][0]-B[k][0] for k in keys];s=sum(B[k][0] for k in keys)
    return f'{sum(d)*100/s:+.3f}% ({sum(x>1e-8 for x in d)}/{len(d)})' if s else '-'
 ks=B.keys()&Z.keys()
 print(a,calc(ks),*[f+':'+calc([k for k in ks if k[0]==f]) for f in sorted(set(k[0] for k in ks))], round(st.mean(Z[k][1] for k in ks)/1e6,2) if ks else '')

import csv,sys,statistics as st,collections,math
rows=list(csv.DictReader(open(sys.argv[1])))
m=collections.defaultdict(list); aux=collections.defaultdict(list)
for r in rows:
    inst,start=r['inst'].split(':')
    k=(start,r['budget'],int(r['len']),r['selector'])
    m[k+(inst,)].append(float(r['dF']))
    aux[k].append((int(r['calls']),int(r['wins']),float(r['sel_ms']),float(r['rep_ms']),float(r['group'])))
insts=sorted({r['inst'].split(':')[0] for r in rows})
def mean_per_inst(k): return [st.mean(m[k+(i,)]) for i in insts]
print("start budget len selector | mean dF (x1e-3) | calls/run wins/run ms/call sel% group")
for start in ('early','late'):
  for budget in ('time','calls'):
    for L in (1,2,3):
      for sel in ('random','window','guided'):
        k=(start,budget,L,sel); v=mean_per_inst(k); a=aux[k]
        c=st.mean(x[0] for x in a); w=st.mean(x[1] for x in a); ms=sum(x[2]+x[3] for x in a)/sum(x[0] for x in a); sp=sum(x[2] for x in a)/max(1e-9,sum(x[2]+x[3] for x in a))
        print(f"{start:5s} {budget:5s} {L} {sel:7s} | {1e3*st.mean(v):7.3f} | {c:8.0f} {w:6.1f} {ms:7.3f} {100*sp:5.1f}% {st.mean(x[4] for x in a):.2f}")
      for a_,b_ in (('guided','random'),('guided','window'),('window','random')):
        d=[x-y for x,y in zip(mean_per_inst((start,budget,L,a_)),mean_per_inst((start,budget,L,b_)))]
        print(f"      {a_}-{b_}: mean {1e3*st.mean(d):+.3f}e-3  se {1e3*st.stdev(d)/math.sqrt(len(d)):.3f}e-3  W/L {sum(x>1e-12 for x in d)}/{sum(x<-1e-12 for x in d)}")

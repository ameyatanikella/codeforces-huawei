from bench import read,st,sys,math
def summary(a,labels):
 keys=sorted(set.intersection(*(set(m) for m in a.values())))
 def base(f):return (a['summit'][f]+a['repeat'][f])/2
 for label in labels:
  d={f:a[label][f]-base(f) for f in keys}
  group={p:[v for f,v in d.items() if f[:3]==p] for p in {f[:3]for f in keys}}
  mu=25*st.mean(d.values());se=25*st.stdev(d.values())/len(d)**.5
  if len(set(map(len,group.values())))==1 and min(map(len,group.values()))>1:se=math.sqrt(sum(st.variance(x)/len(x) for x in group.values()))
  print('%-10s n%d  %+.4f  se %.4f  W/L %d/%d   groups %s'%(label,len(d),mu,se,sum(v>1e-7 for v in d.values()),sum(v<-1e-7 for v in d.values()),' '.join('%+.3f'%sum(v for f,v in d.items()if f[5:7]==t)for t in sorted({f[5:7]for f in d}))))
if __name__=='__main__':
 a=read(sys.argv[1])
 summary(a,sys.argv[2:]or a)

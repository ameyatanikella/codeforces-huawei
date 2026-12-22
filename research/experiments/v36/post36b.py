from pathlib import Path
exec(Path('post36.py').read_text().split('for v in labels:\n print')[0].replace("labels=['v36_g23','v36_g20']","labels=['v36b_g20','v36b_g23']"))
controls=['v27b','v35b','v36_g20','v36_g23']
for v in labels:
 b=v.replace('36b','36')
 print(v,total(v),'to 914',914-total(v),'avg and max ms',st.mean(z[1]for z in results[v].values()),max(z[1]for z in results[v].values()),'max MB',max(z[2]for z in results[v].values()))
 for a in ['v27b',b]+([labels[0]] if v==labels[1]else []):
  g=[score(v,k)-score(a,k)for k in ids]
  print(a,sum(g),'SE',round(5*st.stdev(g),5),'WLT',*[sum((v>0)-(v<0)==s for v in g)for s in [1,-1,0]],'median',st.median(g))
def aggregate(versions):return {k:st.mean(score(v,k)for v in versions)for k in ids}
def delta(a,b):return {k:a[k]-b[k]for k in ids}
base=aggregate(['v27b'])
v36=aggregate(controls[2:])
v36b=aggregate(labels)
for v,r in [('v36',v36),('v36b',v36b)]:print(v,sum(r.values()))
m=delta(v36b,v36);g=delta(v36b,base);h=delta(v36,base)
def desc(x,title):
 print(title,sum(x.values()),'SE',round(st.stdev(x.values())*5,5),'WLT',*[sum((v>0)-(v<0)==s for v in x.values())for s in [1,-1,0]])
 print('worst',[(k,round(float(x[k]),5))for k in sorted(x,key=x.get)[:5]],'best',[(k,round(float(x[k]),5))for k in sorted(x,key=x.get)[-5:]])
desc(m,'v36b minus v36');desc(g,'v36b minus v27b')
for s in (-1,1):
 xx=[k for k in ids if all(s*(score(v,k)-score(v.replace('36b','36'),k))>0 for v in labels)]
 print('same sign',s,xx,sum(m[k]for k in xx))
print('v36b oracle',sum(max(score(v,i)for v in labels)for i in ids))
print('all recorded by case',sum(max(score(v,i)for v in results if i in results[v])for i in ids))
print('losses on 4,10,23',sum(g[k]for k in (4,10,23)), 'all others',sum(g[k]for k in ids if k not in (4,10,23)))
def vec(x):return [float(x[k])for k in ids]
def local(name,a,c):
 rec=co.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):rec[r['file']][r['arm']]=D(r['points'])
 return {i:st.mean(r[a]-r[c]for k,r in rec.items()if int(k.split('_')[1])==i)for i in ids}
samples=[]
for name in ['guardfresh','graphredo']:
 for c,y in [('v27b',g),('v36',m)]:
  d=local(name,'guardpacked',c)
  print(name,c,'sum',sum(d.values()),'r',round(st.correlation(vec(d),vec(y)),4),'MAE',round(st.mean(abs(e)for e in delta(d,y).values()),5),'zero',round(st.mean(abs(e)for e in y.values()),5))
  samples.append((name+'_vs_'+c,d))
with open('../../results/scorecards/v36b_official.csv','w',newline='')as f:
 w=csv.writer(f);w.writerow(['test',*controls,*[v+'_'+stat for v in labels for stat in ['points','ms','MB']],'mean_b_vs_v27b','mean_b_vs_v36','mean_36_vs_v27b',*[z for z,_ in samples]])
 for k in ids:w.writerow([k,*[score(a,k)for a in controls],*[x for v in labels for x in results[v][k]],g[k],m[k],h[k],*[d[k]for _,d in samples]])

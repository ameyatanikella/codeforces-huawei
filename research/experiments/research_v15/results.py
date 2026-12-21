from countone import counts
import csv,statistics as st, collections
def key(row):
 return row['instance'],int(row['seed1']),int(row['seed2'])
p={key(row):row for row in csv.DictReader(open('splice.csv'))}
q={key(row):row for row in csv.DictReader(open('one.csv'))}
c={(x,y,z):t for x,y,z,t in counts()}
assert len(p)==len(q)==len(c)==288
for k in p:
 assert c[k]==int(q[k]['masks']) and p[k]['base']==q[k]['base']
for f in ['h','f','']:
 ks=[k for k in p if k[0].startswith(f)]
 for d,cols in [(p,['masks','paths','legal','better','two','routes','windows','valid','beats']),(q,['masks','extra_arcs','windows','valid','beats'])]:
  print(f,len(ks),[(col,sum(int(d[k][col]) for k in ks)) for col in cols])
 for v in ['edge','splice','one_new_only','one_or_edge','all']:
  x=sum(float(p[k]['base']) for k in ks);s=0;w=0;w2=0
  for k in ks:
   e=float(p[k]['best']);u=float(p[k]['patched']);j=float(q[k]['best'])
   best={'edge':e,'one_new_only':j,'splice':u,'one_or_edge':max(e,j),'all':max(u,j)}[v]
   s+=best;w+=best>float(p[k]['base'])+1e-9;w2+=best>e+1e-9
  print(f,v,'gain%',100*(s/x-1),'wins',w,'better than edge',w2)
# Compare the average of two disjoint half-budget experiments with one full-budget run.
r=collections.defaultdict(dict)
for row in csv.DictReader(open('parents.csv')):r[row['instance']][int(row['seed'])]=float(row['points'])
def stats(fam):
 a=b=d=0
 for name,t in r.items():
  if not name.startswith(fam):continue
  for i in (201,203):
   k=(name,i,i+1)
   a+=t[205];b+=max(t[i],t[i+1]);d+=max(float(q[k]['best']),float(p[k]['patched']))
 print('two half vs full',fam,100*(b/a-1),'all vs full',100*(d/a-1))
for f in ['h','f','']:stats(f)

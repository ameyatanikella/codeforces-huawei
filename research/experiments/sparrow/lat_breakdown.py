from lat_effect import *
def parts(tags):
 out=[]
 for tag in tags:
  table=defaultdict(dict)
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['name'].startswith('latitude:')or float(r['points'])<=0:continue
   j=int(r['name'].split(':')[1]);c=r['case']
   table[c][j]=r
  for c,g in table.items():
   for j,h in g.items():
    if j%2 or j+1 not in g:continue
    path=b/tag/(c+'_'+h['name']+'.log')
    x=next(list(map(float,k.split()[1:]))for k in path.read_text().splitlines()if k.startswith('lat '))
    r=g[j+1];p,q=map(lambda y:float(y['points']),(h,r));m=(p+q)*6.25
    dc=m*(int(r['cost'])-int(h['cost']))/int(h['budget'])
    dr=m*.002*(float(r['risk'])-float(h['risk']))
    val=12.5*(p-q)
    out.append(((tag,c[:3]),x,val,val-dc-dr,dr,dc))
 return out
def report(tags):
 data=parts(tags)
 gs=[fit(data,t)for t in range(2,6)]
 print(len(data),'pairs      total            gain          risk          bill')
 for i in sorted(range(len(names)),key=lambda j:-abs(gs[0][j][0]/gs[0][j][1])):
  print('%-12s'%names[i],*['%+.3f / %.3f'%g[i]for g in gs])
if __name__=='__main__':report(sys.argv[1:])

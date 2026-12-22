from both import *
def read(tags):
 q=defaultdict(lambda:defaultdict(list))
 for tag in tags:
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['points']:continue
   assert float(r['points'])>0,r
   q[tag,r['case']][r['name'].removesuffix(':r')].append(float(r['points']))
 return[{k:st.mean(a)for k,a in g.items()}for g in q.values()]
def report(tags):
 from duels import report as direct
 direct(tags)
if __name__=='__main__':report(sys.argv[1:])

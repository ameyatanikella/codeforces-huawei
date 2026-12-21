"""Head to head on the intersection of tests. Scores are per 25 instances."""
from bench import *
import argparse,re
p=argparse.ArgumentParser()
p.add_argument('tag')
p.add_argument('arms',nargs='*')
p.add_argument('--detail',action='store_true')
p.add_argument('--references',default='kagu,dunlin')
p.add_argument('--minN',type=int,default=0)
p.add_argument('--maxN',type=int,default=10000)
p.add_argument('--single',action='store_true')
def base(arm):return arm.split('@')[0].removesuffix(':r')
def fmt(v):
 if len(v)<2:return f'{len(v)}'
 se=st.stdev(v)/len(v)**.5
 return '%+.3f  %.3f  [%+.3f,%+.3f] %3d/%3d'%(st.mean(v),se,st.mean(v)-1.96*se,st.mean(v)+1.96*se,sum(x>1e-7 for x in v),sum(x<-1e-7 for x in v))
def compare(args):
 rows=collections.defaultdict(lambda:collections.defaultdict(list))
 for tag in args.tag.split(','):
  with (D/(tag+'.csv')).open() as f:
   for r in csv.DictReader(f):
    if r['status']!='OK':raise ValueError('Invalid output for '+r['case']+' '+r['arm'])
    if not args.minN<=int(r['case'].rsplit('_N',1)[1])<=args.maxN:continue
    case=(tag,r['case'])
    k=r['arm'] if args.single else re.sub(':r[0-9]*$','',r['arm'])
    rows[k][case].append(float(r['score']))
 controls=args.references.split(',')
 keys=set.intersection(*(set(rows[x]) for x in controls))
 print('Matched n. Difference, SE, 95% interval, wins/losses per control. '+' vs '.join(controls))
 for a in (args.arms or sorted(rows)):
  cs=sorted(keys&rows[a].keys())
  if len(cs)<2:continue
  x=rows[a]
  v=[[25*(st.mean(x[k])-st.mean(rows[ctrl][k])) for k in cs] for ctrl in controls]
  print('%-28s %3d'%(a[:28],len(cs)), *[fmt(vi)for vi in v],sep='  ')
  if args.detail:
   for grp in sorted(set(k[1].split('/')[0]for k in cs)):
    sel=[i for i,k in enumerate(cs)if k[1].split('/')[0]==grp]
    print('      %-22s %3d'%(grp,len(sel)),*[fmt([vi[i]for i in sel])for vi in v],sep='  ')
if __name__=='__main__':compare(p.parse_args())

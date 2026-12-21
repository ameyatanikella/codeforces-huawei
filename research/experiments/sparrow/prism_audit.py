from pathlib import Path
import csv,os,sys,subprocess as sp,concurrent.futures as cf
d=Path(__file__).parent
b=Path('bin/sparrow')
path=d/'prismAudit.csv'
def each(r):
 t=r['panel'];c=r['case'];group=t[5:].lower()
 data=b/'fringeRaw'/(t+'_'+c+'.txt')
 env=dict(os.environ,START=str(b/t/(c+'_falcon_min.out')),PAIRFILE=str(data))
 with (b/group/(c+'.in')).open() as f:
  s=sp.run([b/'prismProbe'],env=env,stdin=f,stdout=sp.DEVNULL,stderr=sp.PIPE,timeout=85)
 if s.returncode!=0 or not s.stderr.startswith(b'prismAudit'):raise RuntimeError((c,s.returncode,s.stderr[:250]))
 vals=s.stderr.decode().split()[1:]
 assert abs(float(vals[-3])-float(r['extra']))<1.e-7,(r,vals)
 return (t,c,*vals)
if 'collect' in sys.argv:
 jobs=list(csv.DictReader((d/'fringeAudit.csv').open()))
 with cf.ThreadPoolExecutor(7)as group,path.open('x')as f:
  w=csv.writer(f);w.writerow('panel case sets uncapped better over accepted states calls hits seconds avg overpairs best pair triple extra'.split())
  for r in group.map(each,jobs):w.writerow(r);f.flush()
a=list(csv.DictReader(path.open()))
for tag in ['studyAlpine','studyIndigo','all']:
 r=[v for v in a if v['panel']==tag or tag=='all']
 if not r:continue
 def s(k):return sum(float(x[k])for x in r)
 print(tag,len(r),'cases','sets uncapped improved over pairs states calls cap',*[int(s(k))for k in 'sets uncapped better over states calls hits'.split()])
 print('ms per sweep %.3f | scaled average gain per triple %.5f, vs pairs %.5f, best pair %.5f, best triple %.5f, both %.5f, beating both %d'%(1000*s('seconds')/s('calls'),25*s('avg')/s('sets'),25*s('overpairs')/s('sets'),25*s('pair')/len(r),25*s('triple')/len(r),25*(s('pair')+s('extra'))/len(r),sum(float(x['extra'])>1.e-8 for x in r)))

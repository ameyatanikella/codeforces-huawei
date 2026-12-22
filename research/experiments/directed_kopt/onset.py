from swing import *
def run(n,label,modes,limit=.35,epochs=(16,22,28,34),which=1):
 tag='starts'+str(which);group=['one','two'][which-1];raw=read([tag])
 data=[]
 for row in profiles(group,0):
  name=row['id'];file=g/tag/(name+'_startlk.log');r=raw[tag,name]
  history=[line.split()for line in file.read_text().splitlines()]
  final=float(r['startlk']['points']);inp=row['src'].read_bytes()+b'\n'
  for e in epochs:
   t=(' '.join(history[e][2:])+'\n').encode()
   for mode in modes:data.append((name,e,mode,inp+t+t,final))
 random.Random(44899).shuffle(data)
 def work(job):
  name,e,mode,x,final=job
  q=sp.run([g/n],input=x,stdout=sp.PIPE,stderr=sp.PIPE,env=dict(os.environ,EXCHANGE=str(mode),WORK=str(limit)),timeout=15)
  if q.returncode:print(name,mode,e,q.stderr[:300]);q.check_returncode()
  return [name,e,mode,final]+q.stdout.decode().split()
 with (k/(label+'.csv')).open('x')as o,ThreadPoolExecutor(7)as pool:
  w=csv.writer(o);w.writerow(['id','epoch','mode','final']+fields)
  for x in pool.map(work,data):w.writerow(x);o.flush()
def show(label):
 group={}
 for row in csv.DictReader((k/(label+'.csv')).open()):
  group.setdefault((int(row['epoch']),int(row['mode'])),[]).append({x:float(row[x])for x in fields+['final']})
 print('epoch mode initial_gap recovered remaining beatsD wins long_max')
 for (e,m),v in sorted(group.items()):
  t=lambda n:sum(x[n]for x in v)*25/len(v)
  print(e,m,'%.4f %.4f %+.4f'%(t('final')-t('baseline'),t('score')-t('baseline'),t('score')-t('final')),sum(x['score']>x['final']+1e-7 for x in v),int(t('sequential')),int(max(x['longest']for x in v)))
if __name__=='__main__':
 run('lkswing','onset',[0,3,71,103,87,583],.37)
 show('onset')

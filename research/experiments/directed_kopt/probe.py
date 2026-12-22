from audit import *
fields='init baseline second elite score starts steps closed multi checks valid patched mixed sequential exchange joined grafted longest'.split()
def code():return ''.join(source(n)for n in ['alpha','exchange','chain'])
def runprobe(n,label,modes,limit=.42,slice0=0,slice1=50):
 dataset=list(cases())[slice0:slice1]
 jobs=[(p,m)for p in dataset for m in modes]
 random.Random(33676).shuffle(jobs)
 def work(t):
  (a,b),mode=t
  v=b.with_name(b.stem+'~.out')
  inp=paired((a,b))+b'\n'+v.read_bytes()
  q=sp.run([g/n],input=inp,env=dict(os.environ,EXCHANGE=str(mode),WORK=str(limit)),stdout=sp.PIPE,stderr=sp.PIPE,timeout=10)
  if q.returncode:print(b,mode,q.stderr[:500],flush=True);q.check_returncode()
  ans=q.stdout.decode().split();assert len(ans)==len(fields)
  return [a.stem,mode,*ans]
 with (k/(label+'.csv')).open('x')as o,ThreadPoolExecutor(7)as pool:
  w=csv.writer(o);w.writerow(['case','mode']+fields)
  for row in pool.map(work,jobs):w.writerow(row);o.flush()
def summary(label):
 d={}
 for x in csv.DictReader((k/(label+'.csv')).open()):
  d.setdefault(int(x['mode']),[]).append({n:float(x[n])for n in fields})
 print('mode N startsK closedK validK eliteGain LKscore total vs better D wins wonbytype longest')
 for m,r in sorted(d.items()):
  val=lambda n:st.mean(v[n]for v in r)
  print(m,len(r),*[round(val(n)/1000,1)for n in ['starts','closed','valid']],
  *['%+.4f'%(25*x)for x in [val('elite')-val('baseline'),val('score')-val('elite'),val('score')-val('baseline'),val('score')-st.mean(max(v['baseline'],v['second'])for v in r)]],
  sum(x['score']>x['baseline']+1e-8 for x in r),
  [int(sum(v[t]for v in r))for t in ['sequential','exchange','joined','grafted']],int(max(v['longest']for v in r)),flush=True)
if __name__=='__main__':
 n='lkprobe'
 write(n,harness(code()+source('probe'),'checkExchange()'));cc(n)
 runprobe(n,'probeA',[0,1,2,4,8,16,32,37,44,48],.47)
 summary('probeA')

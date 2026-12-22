"""Replace interrupted trials. No selection by output, score or solver label."""
from common import *
import shutil
def interrupted(folder,row):
 q=folder/(row['id']+'_'+row['tag']+'.out')
 info=q.stat()
 return info.st_mtime-getattr(info,'st_birthtime',info.st_mtime)-float(row['elapsed'])>.12
def suspect(tag):
 return [row for row in csv.DictReader(open(f/(tag+'.csv')))if interrupted(g/tag,row)]
def rerun(tag):
 out=tag+'_clock'
 if (f/(out+'.csv')).exists():
  assert not suspect(out)
  return out
 src=g/tag;dst=g/out
 meta=json.load(open(src/'info.json'))
 original=list(csv.DictReader((f/(tag+'.csv')).open()))
 assert len(original)==len(meta['tags'])*len(meta['inputs'])
 todo=[i for i,row in enumerate(original)if interrupted(src,row)]
 if not todo:
  print(tag,len(original),'uninterrupted');return tag
 dst.mkdir(exist_ok=True)
 cases={r['id']:r for r in profiles(meta['group'],meta['sibling'])}
 for lab,exe in meta['exes'].items():
  assert digest(g/lab.rstrip('~').partition(':')[0])==exe,lab
 def retry(num):
  row=original[num].copy()
  t=row['tag'];c=row['id'];r=cases[c];p=r['src'];e,_,mode=t.rstrip('~').partition(':')
  runname=c+'_'+t;limit=meta.get('per_input',{}).get(c,meta['tl'])
  assert r['sha']==meta['inputs'][c]
  env=dict(os.environ,ROUTE_TL=str(limit),ROUTE_RNG=str(meta['seed']),STUDY=mode or '0')
  for n in range(64):
   o=dst/(runname+'.out');log=dst/(runname+'.log')
   if o.exists():
    for path in (o,log):
     tmp=dst/(path.name+'.interrupt.'+str(time.time_ns()))
     if path.exists():path.rename(tmp)
   with p.open('rb')as fi,o.open('xb')as fo,log.open('xb')as err:
    start=time.monotonic()
    sp.run([g/e],stdin=fi,stdout=fo,stderr=err,env=env,check=True,timeout=limit*3+6)
    row['elapsed']=round(time.monotonic()-start,5)
   if not interrupted(dst,row):break
  assert not interrupted(dst,row)
  text=sp.check_output([root/'bin/scorer',p,o],text=True)
  assert text.startswith('valid: yes'),text
  score=dict(re.findall(r'^(\w+): (\S+)',text,re.M))
  for q in ('points','risk','gain','cost'):row[q]=score[q]
  assert 0<float(row['points'])and int(row['cost'])<=int(row['budget'])
  return num,row
 print('interrupted',tag,len(todo),len(original),flush=True)
 meta['clock_corrected_from']=tag;meta['interrupted']=[[original[n]['id'],original[n]['tag']]for n in todo]
 (dst/'info.json').write_text(json.dumps(meta,indent=1))
 for i,row in enumerate(original):
  if i in todo:continue
  for suffix in ['out','log']:
   nm=row['id']+'_'+row['tag']+'.'+suffix
   if not (dst/nm).exists():os.link(src/nm,dst/nm)
 with ThreadPoolExecutor(7)as pool:
  for ix,row in pool.map(retry,todo):original[ix]=row
 with (f/(out+'.csv')).open('x')as fp:
  writer=csv.DictWriter(fp,fieldnames=original[0].keys())
  writer.writeheader();writer.writerows(original)
 assert len(read([out]))==len(meta['inputs'])and not suspect(out)
 return out
def fix():
 for name in ['lkcross_14','lkmarch_a','lkpair_17']:
  print('verified',rerun(name),flush=True)
if __name__=='__main__':fix()

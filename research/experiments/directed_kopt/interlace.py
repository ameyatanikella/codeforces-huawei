from audit import *
def build():
 n='lkinterlace';write(n,harness(source('interlace')+source('intertest'),'checkMerge()'));cc(n)
def pairs():
 for a,b in cases():yield a.stem,paired((a,b))+b'\n'+b.with_name(b.stem+'~.out').read_bytes()
def archived():
 for name,group in [('starts1','one'),('starts2','two')]:
  for row in profiles(group,0):
   h=row['id'];f=g/name/(h+'_startlk.log')
   q=[t.split()[2:]for t in f.read_text().splitlines()]
   for t in (24,29):
    doc=row['src'].read_bytes()+b'\n'+(' '.join(q[40]+q[t])+'\n').encode()
    yield name+'_'+h+'_'+str(t),doc
def compare(tag,rows):
 n='lkinterlace'
 def work(z):
  h,b=z
  r=sp.run([g/n],input=b,stdout=sp.PIPE,stderr=sp.PIPE,timeout=7.5)
  if r.returncode:print(h,r.returncode,r.stderr[:300],flush=True);r.check_returncode()
  lines=[v.split()for v in r.stdout.decode().splitlines()]
  assert len(lines)==8
  return [[h,*t]for t in lines]
 with (k/(tag+'.csv')).open('x')as file,ThreadPoolExecutor(7)as pool:
  w=csv.writer(file);w.writerow('name method jobs full generated kept time first second base best changes'.split())
  for res in pool.map(work,rows):w.writerows(res);file.flush()
def result(tag):
 print(tag,'m n jobs complete runtime(ms) changed improve25 maxChanged')
 rows=list(csv.DictReader((k/(tag+'.csv')).open()))
 for m in range(8):
  t=[r for r in rows if int(r['method'])==m]
  d=[float(r['best'])-float(r['base'])for r in t]
  print(m,len(t),round(st.mean(int(r['jobs'])for r in t)),sum(int(r['full'])for r in t),round(st.mean(float(r['time'])*1000 for r in t),2),sum(x>1.e-9 for x in d),'%+.5f'%(25*st.mean(d)),max(int(r['changes'])for r in t))
if __name__=='__main__':
 build();compare('lkinterA',pairs());result('lkinterA');compare('lkinterB',archived());result('lkinterB')

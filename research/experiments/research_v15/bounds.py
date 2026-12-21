from pathlib import Path
import concurrent.futures,subprocess,csv,tempfile,statistics as st
def calc(p):
    with p.open() as f:
        out=subprocess.check_output(['./coupled','solutions/'+p.stem+'_205'],stdin=f,text=True)
    return [p.stem]+out.strip().split(',')
if __name__=='__main__':
 with open('coupled.csv','w') as f,concurrent.futures.ThreadPoolExecutor(4) as p:
    w=csv.writer(f);w.writerow('id tests legal ref separate share0 coupled share1'.split())
    for row in p.map(calc,sorted(Path('dev').glob('*/*.in'))):w.writerow(row);f.flush()
 q=Path('tiny.py').read_text().replace("  def output(bin):",'''  tmp=subprocess.check_output(['./coupled'],input=content,text=True)
  trials.append(tmp)
  def output(bin):''')
 trials=[]
 exec(q)
 print('Bound checks',len(trials),'permutations',sum(int(t.split(',')[0]) for t in trials),'legal orders before budget check',sum(int(t.split(',')[1]) for t in trials))
 for fam in ['h','f','']:
    d=[r for r in csv.DictReader(open('coupled.csv')) if r['id'].startswith(fam)]
    def total(k):return sum(float(r[k]) for r in d)
    print(fam,'slack',*[100*(total(k)/total('ref')-1) for k in ['separate','coupled']],'share',*[total(k)/len(d) for k in ['share0','share1']],'tighter',sum(float(r['coupled'])<float(r['separate']) for r in d))

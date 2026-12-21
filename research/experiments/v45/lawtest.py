import statistics as st,os,csv,subprocess,random
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
b=Path('bin/v45_study')
root=Path('bin/v44_study')
def one(z):
 f,sz,lag,style=z
 name=f.name.split('.')[0]
 pr=root/'dev'/(name+'.in')
 env=os.environ|dict(SEQ=str(f),SAMPLE=str(sz),LAG=str(lag),STYLE=str(style),STAGE='0')
 r=subprocess.run([b/'laws'],input=pr.read_bytes(),capture_output=True,env=env,check=True)
 start,post,end,init,best,sec=map(float,r.stderr.split()[1:])
 order=b/'laws_replay'/f'{name}.{sz}.{lag}.{style}.out'
 order.write_bytes(r.stdout)
 points=float(subprocess.check_output([b/'scorer',pr,order]).split()[-1])
 assert abs(best-points)<1e-8
 return [name,sz,lag,style,start,post,end,best,sec]
if __name__=='__main__':
 (b/'laws_replay').mkdir(exist_ok=True)
 configs=[(3840,0,0),(1920,0,0),(1920,1,0),(1920,8,0),(1920,50,2),(1920,220,2)]
 rows=[(f,*cfg)for f in sorted((root/'walk').glob('*.seq'))for cfg in configs]
 random.Random(1931).shuffle(rows)
 with ThreadPoolExecutor(3)as p:
  data=list(p.map(one,rows))
 with open('research/results/v45/laws.csv','w')as f:
  w=csv.writer(f);w.writerow('name n lag style start post end best seconds'.split());w.writerows(data)
 ref={r[0]:r[-2] for r in data if r[1:4]==[1920,0,0]}
 for cfg in configs:
  a=[r for r in data if tuple(r[1:4])==cfg]
  dif=[r[-2]-ref[r[0]]for r in a]
  print(cfg,len(dif),round(sum(dif)/2,5),sum(x>1e-8 for x in dif),sum(x< -1e-8 for x in dif),round(sum(r[-2]-r[5]for r in a)/2,5), round(1000*st.median(r[-1]for r in a),1))

import pathlib,os,subprocess,concurrent.futures as fu
d=pathlib.Path('bin/stride')
def run(f):
 a=d/'flips'/(f.stem+'.out')
 with f.open() as x,a.open('w') as y:
  r=subprocess.run([str(d/'auditflip')],stdin=x,stdout=y,stderr=subprocess.PIPE,env=dict(os.environ,FLIP='.02',INTERVAL='.19',ROUTE_TL='.33'),check=True)
 score=subprocess.check_output([d/'score',f,a]).splitlines()
 assert score[0]==b'valid: yes',(f,score)
 return r.stderr.count(b'flip')
(d/'flips').mkdir(exist_ok=True)
with fu.ThreadPoolExecutor(8) as pool:
 n=list(pool.map(run,sorted((d/'future').glob('p*.in'))))
print('valid',len(n),'checked reflections',sum(n),'cases with a flip',sum(i>0 for i in n))

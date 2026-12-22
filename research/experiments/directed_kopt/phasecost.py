from speed import *
def probe():
 z=create('pathlk66')
 anchor='qt=q5;pn=q5<.44?12:12;'
 assert z.count(anchor)==1
 z=z.replace(anchor,anchor+'''{static int ph=1;if(q5*10>=ph){printf("p%d %ld %ld %.8f ",ph++,zf,zv,100*exp(xs)/h2);}}''')
 print('full',fp(z),flush=True)
 return z
if __name__=='__main__':
 n='lkphasecost';write(n,probe());cc(n)
 def job(i):
  tl=[2.905,3.398,3.740][i%3]
  a=sp.run([g/n],input=str(i%3),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(tl)),check=True).stdout.split()
  assert len(a)==49 and a[-1]=='1',a
  return [i//3,i%3,tl,a[1],a[2],*sum([a[4+4*j:7+4*j] for j in range(9)],[]),a[-9],a[-7],a[-5],a[-3],a[-1]]
 with (k/'phase66local.csv').open('x') as out:
  w=csv.writer(out)
  w.writerow(('block family tl init initial '+' '.join(f's{i} a{i} v{i}' for i in range(1,10))+' steps accepted end final valid').split())
  for i in range(4):
   with ThreadPoolExecutor(6)as pool:
    xs=list(pool.map(job,range(i*6,i*6+6)))
    w.writerows(xs);out.flush();print(i,xs[0][-5:],flush=True)

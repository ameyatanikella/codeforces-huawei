from common import *
if __name__=='__main__':
 n='lktellcut'
 z=(k/'lkclosure.cpp').read_text()
 z=z.replace('   flow.flow(S,T);','   auto sent=flow.flow(S,T);')
 z=z.replace('abort();',r'''{fprintf(stderr,"failure line %d mode %d flow %.9f m %d round %d L %d H %d core %d\\n",__LINE__,mode,sent,m,it,L,H,n);exit(17);}''')
 z=z.replace('if(!valid)break;',r'''if(!valid)break;
   if(sent>10000)fprintf(stderr,"finite violation %.8f ",sent);''')
 write(n,z);cc(n)
 tests=[(801330+i//3,[196608,81920,65544][i%3])for i in range(30)]
 def job(q):
  seed,m=q;env=dict(os.environ,ROUTE_TL='.96',ROUTE_RNG=str(seed),STUDY=str(m))
  v=sp.run([g/n],input=(g/'balance32/p23_s01_N254.in').read_bytes(),env=env,capture_output=True)
  return seed,m,v.returncode,v.stderr.decode().strip()
 with ThreadPoolExecutor(6)as pool:
  for item in pool.map(job,tests):print(*item,flush=True)

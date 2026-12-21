from base import *
import os,subprocess,glob,statistics as st,csv,math
from bench import bench,base
pre(" BADN=0;\n}",' if(mainPass)fprintf(stderr,"%ld %ld",accepted,iters);')
put('/tmp/ic27/through.cpp')
for i in ('17','20','23'):
 subprocess.run(['g++','-std=c++'+i,'-march=native','-O3',str(base/'through.cpp'),'-o',str(base/('st'+i))],check=True)
files=[p for p in subprocess.check_output(['python3','cases.py','14'],text=True).split() if int(open(p).readline().split()[0])>=250][:16]
bench('compiler.csv','1.25','v20,v26b,st17,st20,st23','12345,20050',files)
rows={}
for x in csv.DictReader(open('compiler.csv')):
 assert x['valid']=='1'
 if x['arm'].startswith('st'):rows.setdefault((x['file'],x['seed']),{})[x['arm']]=int(x['log'].split()[1])
for a in ('st17','st20','st23'):
 r=[x[a]/x['st20']-1 for x in rows.values()]
 print(a,len(r),round(st.mean(x[a]for x in rows.values())),st.mean(r),st.median(r),st.stdev(r)/len(r)**.5)

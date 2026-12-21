from pathlib import Path
import os,subprocess,hashlib,csv,concurrent.futures as cf
b=Path('/tmp/ic27')
for name in ['release','release_b']:
 s=Path(name+'.cpp').read_text()
 left=s.index('#if defined(_WIN32)');right=s.index('struct RNG{',left)
 s=s[:left]+'''static double elapsed(){static unsigned k=0;return .0008*++k;}\n'''+s[right:]
 p=b/(name+'_fixed.cpp')
 p.write_text(s)
 subprocess.run(['g++','-O3','-std=c++20','-march=native',p,'-o',b/(name+'_fixed')],check=True)
files=subprocess.check_output(['python3','mixset.py','792'],text=True).split()
def run(f):
 res=[]
 for name in ['release','release_b']:
  out=subprocess.check_output([b/(name+'_fixed')],stdin=open(f),timeout=15)
  res.append(hashlib.sha256(out).hexdigest())
 return [Path(f).name]+res+[int(res[0]==res[1])]
with cf.ThreadPoolExecutor(max_workers=7) as ex,open('equalwork.csv','w')as h:
 wr=csv.writer(h);wr.writerow(['file','v27','v27b','same']);a=list(ex.map(run,files));wr.writerows(a)
 print('matching orders with deterministic clock',sum(x[-1]for x in a),len(a))

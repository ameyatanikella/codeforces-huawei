"""Re-use the locked proposal targets for the next 27 released solvers."""
from isowork import *
def extra():
 names=sources(90)[63:];assert len(names)==27 and names[-1]=='bushtit'
 jobs=[];all0=[]
 for k in names:
  for label,method in [('equal_',isolate),('observe_',tagged)]:
   src=method(k)
   exe=label+k
   file=b/(exe+'.cpp')
   if file.exists():assert file.read_text()==src,(k,exe)
   if not (file.exists()and file.with_suffix('').is_file()and file.with_suffix('').stat().st_mtime>file.stat().st_mtime):
    jobs.append(exe)
    if not os.getenv('inspect')and not file.exists():file.open('x').write(src)
   all0.append(exe)
 print('extra',len(names),len(jobs),'builds',flush=True)
 if os.getenv('inspect'):return
 for i in range(0,len(jobs),7):
  subprocess.run(['bash',str(d/'compile.sh'),*jobs[i:i+7]],check=True)
  print('completed',min(i+7,len(jobs)),len(jobs),flush=True)
 payload=' '.join(all0)+'\n'
 p=b/'equal_next_arms.txt'
 if not p.exists():p.open('x').write(payload)
 else:assert p.read_text()==payload
 for t in 'LM':
  s=(b/('equal'+t+'.plan')).read_text()
  p=b/('equalNext'+t+'.plan')
  if not p.exists():p.open('x').write(s)
  else:assert p.read_text()==s
if __name__=='__main__':extra()

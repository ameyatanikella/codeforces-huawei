from publish import *
from types import ModuleType
def synth(name,z):
 # Reuse only the locally generated problem family (no judge cases).
 code=Path('research/experiments/sparrow/throughput.py').read_text().split('def make(')[0].split('\n',1)[1]
 m=ModuleType('timed')
 exec(code,m.__dict__)
 s=m.timed(z,name)
 s=s.replace('purse.reset();closeWindows();','purse.reset();iterations=iters;accepted0=accepted;closeWindows();')
 s=s.replace('tide.record(s);++accepted;if(!win.total)offerBest(s);','tide.record(s);++win0;++accepted;if(!win.total)offerBest(s);')
 assert 'iterations=iters' in s and '++win0' in s and '++tries0' in s
 s=s.replace('int g=sim.range(100001),e=sim.range(1001);','int g=sim.range(100001),e=sim.range(1001);if(i==j)g=e=0;')
 s=replace(s,'if(find(succ[x].begin(),succ[x].end(),y)==succ[x].end()){','bool fresh=true;for(int v:succ[x])if(v==y)fresh=false;if(fresh){')
 return s
def run(name):
 s=synth(name,Path('research/sources/former_names','solver_'+name+'.cpp').read_text())
 testname='time_'+name
 compact(testname,s,False)
 # Use plain text for the editor and keep test programs separate from entries.
 shutil.copy(B/(testname+'_min.cpp'),B/(testname+'.txt'))
 for q in [1,0,2]:
  r=sp.run([B/testname],input=str(q)+'\n',text=True,capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='2.0'))
  assert r.stdout.strip().endswith('ok 1')
  print(r.stdout,flush=True)
  with (D/'throughput.txt').open('a')as out:print('local',r.stdout.strip(),file=out)
if __name__=='__main__':run(sys.argv[1])

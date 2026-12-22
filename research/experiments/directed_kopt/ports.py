from common import *
def develop():
 z=base()
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,b)
 # Make this available to the fan sampler. No forward references to prices.
 header=source('ports').replace('void snapshot(const State&s,float data[][505])','void snapshot(const State&s,float data[][505],double scal)')
 sub('static int oldP=2,',header+'static int oldP=2,')
 sub(' int id=0,x=s.pos[u],e=tableQ[u]', ' u=ports.pick(u,r);\n int id=0,x=s.pos[u],e=tableQ[u]')
 sub(' int i=s.pos[u]+1,e=tableQ[u]', ' u=ports.pick(u,a);\n int i=s.pos[u]+1,e=tableQ[u]')
 sub('struct Relief{', 'struct Relief{\n double rate=0;')
 sub('  limit=.70*unit;', '''  limit=.70*unit;
  if(ports.mode)ports.prices(s,frac,rate,unit,base,hurdle,strength,limit);''')
 sub('float(strength*clamp(risk(u,v)-hurdle,0.,limit));','float(strength*(ports.mode?ports.refund(risk(u,v)-hurdle,unit,limit):clamp(risk(u,v)-hurdle,0.,limit)));')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  ports.mode=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('    adjustAt=frac+.052;', '''    relief.rate=1./invT;
    adjustAt=frac+.052;''')
 sub('    if((iters&8191)==0)updateCoalitions(s,rng);', '''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(!(iters&2047)){
     if(relief.strength)ports.snapshot(s,relief.rebate,scal);
     else ports.chosen=0;
    }''')
 sub('    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});\n    gain+=min(ceiling,weightR*opt);','''    double wa=weak(xi,yj),wb=weak(xj,yk),wc=weak(xk,yi);
    double opt=max({wa,wb,wc});
    if((ports.mode&131072)&&relief.strength)opt-=wa==opt?relief.rebate[xi][yj]:wb==opt?relief.rebate[xj][yk]:relief.rebate[xk][yi];
    gain+=min(ceiling,weightR*opt);
    if(!depth)continue;''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"ports %ld %ld %.5f %.4f\n",iters,accepted,ports.discount/max(1,ports.updated),ports.live/max(1,ports.seen));
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 from balanced_clock import test as trial
 # Prepare the next independent inputs and verify the next move in a
 # separate process before benchmarking, so timing never overlaps.
 for job in ['extraset','separationproof']:
  log=j/(job+'.log')
  if not log.exists():
   with log.open('x')as o:
    task=sp.run([sys.executable,'-u',k/(job+'.py')],stdout=o,stderr=sp.STDOUT)
    print(job,task.returncode,flush=True)
 n='lkports';write(n,develop());cc(n)
 modes=[0,1,2,4,8,16,32,64,512,1024,2048,4096,8192,16384,32768,32772,98304,131072,131076,139264,163840]
 tag='lkports_a'
 trial(tag,'balance7',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk23','pathlk26','pathlk27','pathlk28'],3.6,989242)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a*b,3)for a,b in zip(map(st.mean,zip(*vals)),[1e-6,.001,1,1])])
 report([tag])

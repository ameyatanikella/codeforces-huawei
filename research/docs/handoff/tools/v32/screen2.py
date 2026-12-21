import subprocess,os,csv,re,random,sys
from pathlib import Path
w=Path(sys.argv[1]);gen=sys.argv[2];out_csv=w/sys.argv[3];seeds=[int(x) for x in sys.argv[4].split(',')];rngs=sys.argv[5].split(',')
configs_all=[('base',[]),('slack11',['slack=1.1']),('minc100',['bmode=1','slack=1.0']),('minc105',['bmode=1','slack=1.05']),('anti8',['chain=8','anti=1','slack=1.1']),('sparse',['gexp=8','slack=1.05']),('correlated',['rcorr=0.9']),('precedence',['edges=8','span=25']),('windows',['win=0.05']),('constrained',['edges=3','span=60','win=0.1','slack=1.1'])]
configs_all+=[('minc110',['bmode=1','slack=1.10']),('minc118',['bmode=1','slack=1.18'])]
configs=[c for c in configs_all if c[0] in sys.argv[7].split(',')]
arms={'base':('0','-1','0'),'gsub1':('1','-1','0.88'),'gmu1':('0','1','0.88'),'gboth':('1','1','0.88'),'sub1':('1','-1'),'sub2':('2','-1'),'mu1':('0','1'),'sub1mu1':('1','1'),'sub2mu1':('2','1')}
sel=sys.argv[6].split(',')
with out_csv.open('w') as f:
 wr=csv.writer(f);wr.writerow(['config','seed','rng','arm','points','valid'])
 for ci,(label,knobs) in enumerate(configs):
  for seed in seeds:
   inp=w/f'in_{label}_{seed}.in'
   if not inp.exists(): subprocess.run(['python3','-I',gen,str(inp),'500',str(seed)]+knobs,check=True,stdout=subprocess.DEVNULL)
   for rng in rngs:
    order=list(sel);random.Random(hash((label,seed,rng))%1000).shuffle(order)
    for arm in order:
     sub,mu,gate=arms[arm];o=w/'o.out'
     env=dict(os.environ,ROUTE_TL='1.1',ROUTE_RNG=rng,V32_SUB=sub,V32_MU=mu,V32_GATE=gate)
     with inp.open() as fi,o.open('w') as fo: subprocess.run([str(w/'dev')],stdin=fi,stdout=fo,env=env,check=True)
     s=subprocess.run([str(w/'scorer'),str(inp),str(o)],capture_output=True,text=True).stdout
     m=re.search(r'points: ([\d.]+)',s);wr.writerow([label,seed,rng,arm,m[1] if m else 0,'valid: yes' in s]);f.flush()

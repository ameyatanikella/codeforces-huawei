"""Measure remaining opportunities on already polished orders. Separate from timing panels."""
from pathlib import Path
import csv,subprocess as sp,statistics,sys
b=Path('bin/v41_study')
r=Path('research/results/v41')
s=(b/'release_readable.cpp').read_text()
i=s.index(' vector<pair<string,vector<int>>>seeds;')
s=s[:i]+r'''
 vector<int> p(N);
 for(int &x:p)x=int(readInt())-1;
 if(!validOrder(p)||fullCost(p)>B)return 1;
 State curr;curr.init(p);offerBest(curr);
 if(N>=50){
  edgePrices(curr.invQG);initQ(12);
  for(double&v:shock)v=-log(-log((rng.range(1048576)+.5)/1048576.));
  scal=.001+38*min(.01,curr.invQG);
  WindowPenalty w;fill_n(w.multiplier,N,4);w.init(curr);
  static Weave mix;
  RNG wr(rng.s^0x6742fd13ULL);
  double start=elapsed();
  int changed=0;
  for(int t=0;t<512;t++){
   if(!(t&31)){
    for(int a=0;a<N;a++){
     BESTV[a]=-1e9;
     for(int c:preferred[a])BESTV[a]=max(BESTV[a],sv(a,c)*curr.invQG-.002*rv(a,c)-gammaX*bid[c]);
    }
    refreshBad(curr);
   }
   changed+=mix.drive(curr,w,wr,1.e30,1.,1.e6,start+30);
  }
  fprintf(stderr,"%d %.7f\n",changed,elapsed()-start);
 }else fprintf(stderr,"0 0\n");
 for(int x:BEST.p)printf("%d ",x+1);
 puts("");
}
'''
(b/'replay.cpp').write_text(s)
sp.run(['g++','-std=c++23','-O3','-march=native',b/'replay.cpp','-o',b/'replay'],check=True)
tag=sys.argv[1]
panel=list(csv.DictReader((r/(tag+'.csv')).open()))
arms=list(dict.fromkeys(row['arm'] for row in panel))
assert arms[:3]==['v38_original','v36d','release']
scratch=b/'replay.out'
with (r/(tag+'_replay.csv')).open('w') as f:
    w=csv.writer(f)
    w.writerow('name arm before after change accepted seconds'.split())
    for j,arm in enumerate(arms[:3]):
        d=[];times=[]
        for row in panel:
            if row['arm']!=arm:continue
            assert int(row['status'])==0
            name=row['name']
            inp=b/tag/(name+'.in')
            order=b/tag/(name+'.'+str(j)+'.out')
            run=sp.run([b/'replay'],input=inp.read_bytes()+b'\n'+order.read_bytes(),check=True,capture_output=True)
            scratch.write_bytes(run.stdout)
            result=sp.run([b/'scorer',inp,scratch],check=True,capture_output=True,text=True)
            before=float(row['score'])
            after=float(dict(line.split(': ',1) for line in result.stdout.splitlines())['points'])
            assert after>=before-1.e-9
            n,dt=run.stderr.decode().split()
            w.writerow([name,arm,before,after,after-before,int(n),dt])
            d.append(after-before);times.append(float(dt))
        print(arm,len(d),'starts',sum(x>1.e-9 for x in d),'improved, points per 25',round(25*statistics.mean(d),5),'mean ms',round(1000*statistics.mean(times),2),flush=True)

import sys,os,glob,random,re,csv,time,subprocess as sp,tempfile
from concurrent.futures import ThreadPoolExecutor
R='/Users/ameya/Downloads/files/';C=R+'bin/cf_local/cases/';H=R+'research/experiments/opus915/'
K=dict(curve=(0,.11,.3),CH=(.03,.059,.12),fade=(.035,.058,.095),factor=(1.3,1.82,2.5),iprice=(.15,.35,.7),pEnd=(.55,.747,.92),kept=(1.0,1.4,1.9),lay=(7,12,20),fan=(7,10,13),P0=(.5,1,2),P1=(1.2,2,3.3),mir=(.2,.385,2),wR=(.6,.82,1.05),lR=(.2,.34,.55),pR=(.45,.7,1.05),rec=(1.0,1.63,2.6),nK=(16,30,54),lose=(1.6,2.52,4),T0=(.22,.38,.65),T1=(.035,.055,.088),sl=(.6,1,1.6),lenG=(4,7,12),gap=(3,6,10),coal=(3,6,8))
def main(tag,secs,fams):
    t0=time.time();rnd=random.Random(tag);cs={f:sorted(glob.glob(C+f'confirm371/{f}*.in')+glob.glob(C+f'doe1_fresh/{f}*.in')+glob.glob(C+f'relay1_fresh/{f}*.in')) for f in fams}
    fh=open(H+f'runs/{tag}.csv','w');w=csv.writer(fh)
    def job(i):
        if time.time()-t0>secs: return None
        f=fams[i%len(fams)];c=cs[f][i//len(fams)%len(cs[f])];lv={k:rnd2[i].choice((0,1,2)) for k in K}
        e=dict(os.environ,ROUTE_TL='4.75',ROUTE_RNG=str(1000+i));e.update({k:str(K[k][v]) for k,v in lv.items()})
        with tempfile.NamedTemporaryFile(suffix='.out') as t:
            t.write(sp.run([H+'kd_cpu'],stdin=open(c),capture_output=True,env=e).stdout);t.flush()
            q=sp.run([R+'bin/scorer',c,t.name],capture_output=True,text=True).stdout
        m=re.search(r'points: (\S+)',q);return [f,c[len(C):],float(m[1]) if m and 'valid: yes' in q else -1]+[lv[k] for k in K]
    n=20000;rnd2=[random.Random(f'{tag}{i}') for i in range(n)]
    with ThreadPoolExecutor(9) as ex:
        for r in ex.map(job,range(n)):
            if r: w.writerow(r);fh.flush()
if __name__=='__main__': main(sys.argv[1],float(sys.argv[2]),sys.argv[3].split(','))

"""Group error bars by generated family. Keep chronological prefixes separate."""
import csv, os, struct, math, sys, statistics as st, subprocess as sp
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from locate import D
phases=[21,44,63,83]
fname=Path('cfstat/chain121.csv')
def generate(args):
    i,path=args
    stem=path.name.split("_thermalpath")[0]
    n=int(stem.split("_N")[-1])
    group=int(stem.split("_")[1])
    assert 1<=group<=25 and n>=200
    if ":" in path.name:
        other=path.with_name(path.name.split(":")[0]+".bin")
    else:
        other=path.with_name(path.stem+":ROUTE_RNG=93871.bin")
    data=D/stem.split('_')[0]/(stem+'.in')
    with data.open("rb")as f:
        result=sp.run([D/'labels121',path.with_suffix('.err'),path,path.with_suffix('.out'),other.with_suffix('.out')],stdin=f,capture_output=True,timeout=20)
    if result.returncode:raise ValueError((path,result.returncode,result.stderr[-210:]))
    step=17*4*(n-1)
    assert len(result.stdout)==4*step
    return [i,group,path.name,n, b''.join(struct.pack('<iiii',i,group,t,n-1)+result.stdout[k*step:(k+1)*step] for k,t in enumerate(phases))]

def collect():
    fns=[f for f in sorted((D/'drift1').glob('*_thermalpath*.bin'))if int(f.name.split('_N')[-1].split('_')[0])>=200]
    assert len(fns)==168
    with ThreadPoolExecutor(min(4,int(os.environ.get("WORKERS",4)))) as ex:
        rows=list(ex.map(generate,enumerate(fns)))
    with (D/'seq121.bin').open('wb') as f,open('cfstat/seq121_index.csv','w',newline='')as q:
        w=csv.writer(q);w.writerow(['id','group','file','n'])
        for i,g,name,n,b in rows:w.writerow([i,g,name,n]);f.write(b)
    print('paths training heldout, links',sum(g<=14 for _,g,*_ in rows),sum(g>14 for _,g,*_ in rows),sum((r[3]-1)*4 for r in rows))
    with fname.open('wb') as out:
        sp.run([D/'train121',D/'seq121.bin','cfstat/chain121_weights.csv'],stdout=out,check=True,timeout=120)
def readout():
    obs=[{k:float(v)for k,v in r.items()}for r in csv.DictReader(fname.open())]
    groups=sorted({r['group'] for r in obs})
    assert min(groups)>=15
    print('held-out groups',len(groups),'cases',len(obs)//(6*4))
    output=[]
    for phase in [0]+phases:
        data=[r for r in obs if (not phase or r['phase']==phase)]
        for code in (-3,-2,-1,5,14,16):
            a=[r for r in data if r['model']==code]
            for tag in ('loss','marginal','both','own','other','unanimous','recall'):
                if code<0 and tag in ('loss','marginal'):continue
                ref=14 if code==16 else 5 if tag in ('loss','marginal') else -1
                b=[r for r in data if r['model']==ref]
                assert [r['id']for r in a]==[r['id']for r in b]
                delta=[st.fmean(u[tag]-v[tag]for u,v in zip(a,b)if u['group']==g) for g in groups]
                ave=st.fmean(st.fmean(r[tag]for r in a if r['group']==g)for g in groups)
                output.append(dict(epoch=phase,model=code,key=tag,groups=len(groups),value=ave,ref=ref,diff=st.fmean(delta),se=st.stdev(delta)/math.sqrt(len(groups)),pos=sum(v>0 for v in delta)))
    with open('cfstat/chain121_eval.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(output[0]));w.writeheader();w.writerows(output)
    print('model loss marginal both own other unanimous recall diff_both SE')
    for k in (-3,-2,-1,5,14,16):
        row={r['key']:r for r in output if r['model']==k and not r['epoch']}
        print(k,*[round(row.get(key,{'value':0.})['value'],5) for key in ('loss','marginal','both','own','other','unanimous','recall')],round(row['both']['diff'],5),round(row['both']['se'],5))
if __name__=="__main__":
    if '--read' not in sys.argv:collect()
    readout()

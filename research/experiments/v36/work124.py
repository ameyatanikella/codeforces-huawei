"""Compare GNU code generation on a frozen search trace, never use as a submission."""
from pathlib import Path
import sys, math, csv, json, os, statistics as st
from collections import defaultdict
from candidatec import immutable, sha, DEST
from cftrial import variant,OUT
from squeeze import build

methods=['gccbase','gccbig','gccroll','gccplain']
alternatives=['lane','undo','both']
methods.extend('gcc'+k for k in alternatives)
path=DEST.parent/'measure124'
def create():
    base,record=build(variant('equalwork',{}))
    files={}
    for name,flag in zip(methods,('', 'O3','O3,unroll-loops','O3,no-tree-vectorize')):
        raw=base
        if flag:
            i=raw.find('using namespace std;')
            assert i>0
            raw=raw[:i]+'#if defined(__GNUC__) && !defined(__clang__)\n#pragma GCC optimize("'+flag+'")\n#endif\n'+raw[i:]
        src=path/(name+'.cpp')
        immutable(src,raw)
        files[name]=sha(src)
        print(name,len(raw)+raw.count('\n'),sha(src)[:16])
    for part in alternatives:
        name='gcc'+part
        raw,_=build(variant('work124'+part,{}))
        src=path/(name+'.cpp')
        immutable(src,raw);files[name]=sha(src)
        print(name,len(raw)+raw.count('\n'),sha(src)[:16])
    immutable(Path('cfstat/work124_full.json'),json.dumps(files,sort_keys=True,indent=2)+'\n')
    files=[]
    for f in sorted((OUT/'cases'/'auditupdated1').glob('*_s00_N*.in')):
        if int(f.stem.split('_N')[1])>=180:
            files.append(f)
            immutable(path/'samples'/f.name,f.read_bytes())
    assert len(files)==22,len(files)
def gather(tag,std):
    d=OUT/('gnu'+str(std))/'runs'/tag
    raw=defaultdict(dict)
    index=json.loads(Path('cfstat/work124_full.json').read_text())
    expected=json.loads((d/'plan.json').read_text())
    status={z['name']:z['source_sha']for z in expected['arms']}
    assert all(status[k]==index[k]for k in methods)
    for r in csv.DictReader((d/'scores.csv').open()):
        if r['arm']in methods:
            f=d/(r['file']+'_'+r['arm']+'.err')
            assert sha(f)==r['log_sha']
            vals=[line.split()for line in f.read_text().splitlines() if line.startswith('LOOP ')]
            assert len(vals)==1 and r['status']=='OK',(f,r['status'],vals)
            k,*counts=vals[0][1:-1]
            assert int(k)==1572864,(k,f)
            raw[r['file']][r['arm']]=(r['sha256'],counts,float(vals[0][-1]),float(r['cpu']))
    assert len(raw)==22
    return raw
def summarize(raw,std):
    rows=[]
    for name in methods:
        data=[]
        for key,rec in raw.items():
            base=rec[methods[0]];test=rec[name]
            rows.append(dict(standard=std,case=key,method=name,identical=int(base[:2]==test[:2]),
                      time=test[2],cpu=test[3],workratio=base[2]/test[2],cpuratio=base[3]/test[3]))
            data.append(rows[-1])
        matched=[r for r in data if r['identical']]
        if len(matched)<3:
            print(std,name,'trace matches',len(matched));continue
        logs=[math.log(r['workratio'])for r in matched]
        c,se=st.fmean(logs),st.stdev(logs)/math.sqrt(len(logs))
        print(std,name,len(matched),*[round(math.exp(x),5)for x in (c,c-2.08*se,c+2.08*se)],round(st.median(r['cpuratio']for r in matched),5))
    return rows
if __name__=='__main__':
    if len(sys.argv)==1:create()
    else:
        rec=[row for s in (20,23)for row in summarize(gather(sys.argv[1],s),s)]
        with open('cfstat/work124.csv','w',newline='') as f:
            w=csv.DictWriter(f,list(rec[0]));w.writeheader();w.writerows(rec)

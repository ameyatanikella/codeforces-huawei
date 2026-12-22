"""Build open ejection chains directly on the original v38 walk."""
from pathlib import Path

d=Path(__file__).resolve().parent
root=d.parents[2]
base=(root/'research/sources/former_names/solver_v38_original.cpp').read_text()
defaults=dict(every=8192,start=.22,depth=6,width=5,equal=0,noise=.7,credit=1.)

def transform(s=base,conf=None):
    # None emits the instrumented study. A dict freezes the named options.
    study=conf is None
    if not study:
        assert not conf.keys()-defaults.keys()
    body=(d/'alt.inc').read_text()
    params=[]
    for k,v in defaults.items():
        t,f=('int','atoi') if isinstance(v,int) else ('double','atof')
        raw=f'{f}(envs("ALT_{k.upper()}","{v}"))' if study else str(conf.get(k,v))
        params.append(f'{t} {k}={raw};')
    body=body.replace('OPTIONS','\n '.join(params))
    body=body.replace('METRICS','long visits=0,accepted=0,multi=0,legs=0;' if study else '')
    body=body.replace('VISIT','++visits;' if study else '')
    body=body.replace('COUNT','++accepted;multi+=rounds>0;legs+=rounds;' if study else '')
    def insert(needle,code):
        nonlocal s
        assert s.count(needle)==1,needle
        s=s.replace(needle,code+needle)
    insert('static void anneal(',body+'\n')
    insert(' double nextMerge=.625;', ''' static Parcel parcel;
 RNG parcelRng(rng.s^0x7a7f571c10ULL);
''')
    insert('   if(soft&&dual.mode','''   if(soft&&parcel.every>0&&!(iters&(parcel.every-1))&&frac>=parcel.start&&frac<stopsoft)
    accepted+=parcel.drive(s,win,parcelRng,invT,price,pressure,deadline);
''')
    if study:
        insert('static bool chainStep(', 'static long altCalls=0;\n')
        insert(' oldKey[depth]=',' ++altCalls;')
        insert(' closeWindows();\n offerBest(s);',r''' fprintf(stderr,"stats %ld %ld %ld\nparcel %ld %ld %ld %ld\n",altCalls,iters,accepted,parcel.visits,parcel.accepted,parcel.multi,parcel.legs);
''')
    return s

if __name__=='__main__':
    out=root/'bin/v43_study'
    out.mkdir(exist_ok=True)
    (out/'alt.cpp').write_text(transform())

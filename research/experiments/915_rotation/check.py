import random,resource,statistics,subprocess,os
from pathlib import Path
d=Path(__file__).parent
cases=sorted(Path('bin/dunlin_base/balance64').glob('*s01*.in'))
random.Random(915).shuffle(cases)
ratios={x:[] for x in ('clean','transplant')}
for case in cases:
    arms=['base','clean','transplant']
    random.Random(case.name).shuffle(arms)
    times={}
    paths=set()
    data=case.read_bytes()
    for arm in arms:
        before=resource.getrusage(resource.RUSAGE_CHILDREN)
        result=subprocess.run([d/(arm+'_fixed')],input=data,capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='0.75'))
        after=resource.getrusage(resource.RUSAGE_CHILDREN)
        times[arm]=after.ru_utime-before.ru_utime
        paths.add(result.stdout)
    assert len(paths)==1,case
    for arm in ratios:ratios[arm].append(times['base']/times[arm])
    print(case.stem,*[round(x[-1],3) for x in ratios.values()],flush=True)
print({arm:(statistics.median(x),statistics.geometric_mean(x)) for arm,x in ratios.items()})

import csv
import os
import random
import resource
import statistics
import subprocess
import sys
from pathlib import Path

root=Path(__file__).parent
panel=Path('bin/cf_local/cases/chain915_fresh')
cases=sorted(panel.glob('*_s01_*.in'))
random.Random(5915).shuffle(cases)
base=Path('research/experiments/915_rotation/base_fixed')
arms={name:root/(name+'_fixed') for name in sys.argv[2:] if (root/(name+'_fixed')).exists()}
arms.update(memo=base)
ratios={name:[] for name in arms if name!='memo'}
matches={name:0 for name in ratios}
exact={name:0 for name in ratios}
with (root/('fixed_'+sys.argv[1]+'.csv')).open('w') as stream:
    writer=csv.writer(stream)
    writer.writerow(['case','arm','seconds','ratio','valid','identical','points'])
    for case in cases[:int(sys.argv[1])]:
        data=case.read_bytes()
        labels=list(arms)
        random.Random(case.name).shuffle(labels)
        outputs={}
        for label in labels:
            before=resource.getrusage(resource.RUSAGE_CHILDREN)
            result=subprocess.run([arms[label]],input=data,capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='0.90',ROUTE_RNG='12345'))
            after=resource.getrusage(resource.RUSAGE_CHILDREN)
            outputs[label]=(after.ru_utime-before.ru_utime,result.stdout)
        time,out=outputs['memo']
        for label,(duration,order) in outputs.items():
            f=root/'fixed_order.out'
            f.write_bytes(order)
            scorer=subprocess.run(['bin/scorer',case,f],capture_output=True,text=True)
            good=scorer.returncode==0
            points=float(next(line for line in scorer.stdout.splitlines() if line.startswith('points:')).split()[1])
            writer.writerow([case.stem,label,duration,time/duration,good,out==order,points])
            if label in ratios:
                ratios[label].append(time/duration)
                matches[label]+=out==order
                exact[label]+=good
        stream.flush()
    for label,ratio in ratios.items():
        print(label,len(ratio),matches[label],exact[label],round(statistics.median(ratio),4),round(statistics.geometric_mean(ratio),4),flush=True)

import csv
import json
import os
import random
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

panel = Path(sys.argv[1])
output = Path(sys.argv[2])
seconds = sys.argv[3]
siblings = set(map(int,sys.argv[4].split(',')))
arms = dict(s.split('=',1) for s in sys.argv[5:])
cases = [row for row in json.loads((panel/'manifest.json').read_text())['cases'] if row['sibling'] in siblings]
random.Random(194002).shuffle(cases)
output.mkdir(exist_ok=True,parents=True)

def run(row):
    source = panel/(row['id']+'.in')
    order = list(arms)
    random.Random(row['seed']).shuffle(order)
    scores = []
    for arm in order:
        target = output/(row['id']+'_'+arm+'.out')
        seed = '8675309' if arm == 'memo2' else '12345'
        with source.open('rb') as stdin,target.open('wb') as stdout:
            subprocess.run([arms[arm]],stdin=stdin,stdout=stdout,check=True,timeout=35,
                           env=dict(os.environ,ROUTE_TL=seconds,ROUTE_RNG=seed))
        verdict = subprocess.run(['bin/scorer',source,target],text=True,capture_output=True)
        points = float(next(s for s in verdict.stdout.splitlines() if s.startswith('points:')).split()[1])
        scores.append((row['id'],row['family'],arm,points,verdict.returncode == 0))
    return scores

with (output/'scores.csv').open('w') as stream,ThreadPoolExecutor(3) as pool:
    writer = csv.writer(stream)
    writer.writerow(['case','family','arm','points','valid'])
    for i,scores in enumerate(pool.map(run,cases),1):
        writer.writerows(scores)
        stream.flush()
        if i%5==0:
            print(i,'/',len(cases),flush=True)

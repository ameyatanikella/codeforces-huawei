import csv,sys
from pathlib import Path
sets=[]
for tag in ['ascent100','aloft100','glide100']:
 records=list(csv.DictReader(open('bin/cf_local/runs/'+tag+'/scores.csv')))
 hashes={r['input_sha'] for r in records}
 assert len(hashes)==100 and all(not hashes.intersection(prev)for prev in sets)
 sets.append(hashes)
 print(tag,len(records),'rows',len(hashes),'unique inputs')

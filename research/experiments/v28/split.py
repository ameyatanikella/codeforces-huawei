from pathlib import Path
import csv
rows=list(csv.DictReader(open('confirm.csv')))
assert len(rows)==680 and all(x['valid']=='1' and not x['log'] for x in rows)
with open('primary.csv','w')as g:
 w=csv.DictWriter(g,list(rows[0]));w.writeheader()
 w.writerows(x for x in rows if x['arm']!='holes')

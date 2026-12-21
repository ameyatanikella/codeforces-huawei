from pathlib import Path
import csv,sys,statistics as st
import zipfile,subprocess as sp
rows=[]
for filename,base in [('clip','base')]+[(s,'ref') for s in 'relax mob chunks runs bypass focus memory combo lock scale energy verifyenergy confirm'.split()]+[('actual','solver_v17_submit')]:
    cases={}
    for r in csv.DictReader(open(filename+'.csv')):
        key=(r['family'],r['instance'],r['seed'])
        cases.setdefault(r['arm'],{})[key]=float(r['points'])
    for a,C in cases.items():
        B=cases[base]
        if a==base:continue
        assert B.keys()==C.keys()
        for fam in ['all']+sorted(set(k[0] for k in B)):
            K=[k for k in B if fam=='all' or fam==k[0]]
            b=sum(B[k] for k in K);c=sum(C[k] for k in K)
            w=sum(C[k]-B[k]>1e-8 for k in K)
            l=sum(B[k]-C[k]>1e-8 for k in K)
            rows.append([filename,base,a,fam,len(K),round(b,7),round(c,7),round((c/b-1)*100,5),w,l,len(K)-w-l])
with open('comparisons.csv','w') as f:
    w=csv.writer(f);w.writerow('screen baseline variant family n sum_v17 sum_candidate percent_change wins losses ties'.split());w.writerows(rows)
for x in rows:
    if x[3]=='all' and x[0] in ['actual','confirm','verifyenergy']:print(x)
with zipfile.ZipFile('../routing_v18_evidence.zip','w',zipfile.ZIP_DEFLATED) as z:
    for s in ['solver_v17.cpp','solver_v17_submit.cpp','solver_v18.cpp','solver_v18_submit.cpp','v17_judge_scorecard.csv']:z.write('../'+s,s)
    for s in ['../../local_scorer.cpp','../research_v16/minify.py','README.md','replay.sh']:z.write(s,Path(s).name)
    for p in sorted(Path('.').iterdir()):
        if p.suffix in ['.csv','.manifest','.py','.sh'] and p.name not in ['report.py','replay.sh','release.py','trace.py']:z.write(p,'research_v18/'+p.name)
    for p in Path('../ex').glob('*.in'):z.write(p,'ex/'+p.name)

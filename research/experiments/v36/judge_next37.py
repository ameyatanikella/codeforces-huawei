"""Keep paired compiler runs for each user-tested version, with one statistical unit per official case."""
import csv,json,sys,re
from pathlib import Path
from decimal import Decimal as D
from post37 import keys, add, historical, RESEARCH, sha, interval
def write(p,rows):
 with p.open('w',newline='')as f:
  w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
def analyze(name):
 assert re.fullmatch('v37[b-z]',name)
 path=RESEARCH/'results'/name
 path.mkdir(exist_ok=True)
 versions=['v36d']+(['v37b'] if name>'v37b' else [])+(['v37c'] if name>'v37c' else [])+['v37','v36c','v27b']
 tests=[];detail=[];summary=[]
 for c in ['23','20']:
  file=Path(f'../v37/posted{name[1:]}g{c}.raw')
  if not file.exists():continue
  add(c,file,name)
  data=historical(name+'_g'+c)
  for v in versions:
   ref=historical(v if v=='v27b'else v+'_g'+c)
   times=[data[i][1]for i in keys]
   for i in keys:
    s,ms,mb=data[i]
    detail.append(dict(tag=name,compiler=c,test=i,baseline=v,score=s,control=ref[i][0],change=s-ref[i][0],ms=ms,mb=mb,file_sha=sha(file)))
  tests.append(c)
 def wlt(xs):return '/'.join(str(sum((x>0)-(x<0)==y for x in xs))for y in (1,-1,0))
 for v in versions:
  raw={c:[a for a in detail if a['compiler']==c and a['baseline']==v]for c in tests}
  for c in tests+(['mean']if len(tests)==2 else []):
   group=tests if c=='mean'else [c]
   def field(k):return [sum(raw[std][j][k]for std in group)/len(group) for j in range(25)]
   x=field('change')
   lo,hi=interval([float(d) for d in x])
   score=sum(field('score'));primary=sum(field('control'))
   assert sum(x)==score-primary
   row=dict(name=name,compiler=c,baseline=v,score=score,control=primary,delta=sum(x),gap=915-score,wlt=wlt(x),lo=lo,hi=hi,
            case10=x[9],case23=x[22],others=sum(x)-x[9]-x[22],max_ms=max(field('ms'))if c!='mean'else'',max_mb=max(field('mb'))if c!='mean'else'')
   summary.append(row)
   if v in ('v36d','v37','v37b','v37c')or c=='mean':print(v,c,score,row['delta'],row['gap'],row['wlt'],round(lo,5),round(hi,5),'10',x[9],'23',x[22],'rest',row['others'],row['max_ms'],row['max_mb'])
   if v=='v36d'and c=='mean':
    best=sorted(zip(x,keys));print('extremes',best[:4],best[-4:])
    print('same signs',[[k for k in keys if all(sign*raw[cc][k-1]['change']>0 for cc in group)]for sign in [1,-1]])
 write(path/'judge_by_case.csv',detail);write(path/'judge_summary.csv',summary)
if __name__=='__main__':analyze(sys.argv[1])

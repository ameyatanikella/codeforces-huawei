"""Check that timed reruns in the active CSV are unique and match
the local scorer. Do not look at the interrupted trial's score."""
from pathlib import Path
import sys,csv,subprocess as sp
b=Path('bin/sparrow')
d=Path(__file__).parent
def validate(tag,folder):
 seen={}
 for row in csv.DictReader((d/(tag+'.csv')).open()):
  a=(row['case'],row['name'])
  assert a not in seen,a
  seen[a]=row
 altered=set();dur=[]
 for file in (b/(tag+'_suspended')).glob('*.csv'):
  src=next(csv.reader(file.open()))
  assert abs(float(src[2]))>=.4 and file.with_suffix('.out').is_file()
  c,k=src[3:5]
  r=seen[c,k]
  out=b/tag/(c+'_'+k+'.out')
  check=sp.check_output(['bin/scorer',b/folder/(c+'.in'),out],text=True).split()
  assert check[1]=='yes'and int(check[3])==int(r['cost']) and int(check[5])==int(r['budget'])
  assert float(check[7])==float(r['gain']) and float(check[9])==float(r['risk'])
  assert float(check[-1])==float(r['points']) and float(r['points'])>0
  altered.add((c,k));dur.append(float(r['time']))
 print(tag,len(seen),'unique results,',len(dur),'interruptions,',len(altered),'rescored replacements',min(dur,default=0),max(dur,default=0))
if __name__=='__main__':validate(*sys.argv[1:])

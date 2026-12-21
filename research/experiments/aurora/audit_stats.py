from pathlib import Path
import statistics as st,csv,sys
root=Path('bin/stride')
out=Path(__file__).parent
for tag in sys.argv[1:]:
 d=root/tag
 a=[]
 for r in csv.DictReader((out/(tag+'.csv')).open()):
  name='_'.join(r[k]for k in ('case','seed','arm'))
  f=d/(name+'.log')
  z=f.read_text().split()
  if not z:continue
  if len(z)!=9:
   print(name,z[:2]);continue
  a.append([r['case'],r['seed'],r['arm'],float(r['time']),float(z[0]),*map(int,z[1:]),float(r['cost'])/float(r['budget'])])
 if not a:continue
 with (out/(tag+'_details.csv')).open('w',newline='')as fp:
  w=csv.writer(fp);w.writerow('id seed arm wall solver mirror trellis band windows polish retry_trellis retry_band capped cost_fraction'.replace('windows','post_trellis_available' if tag=='halfclock' else 'windows').split());w.writerows(a)
 print(tag,len(a),'worst time',max(v[3]for v in a),max(v[4]for v in a),'stages entered',[sum(v[j]>0 for v in a)for j in range(5,13)],'totals',[sum(v[j]for v in a)for j in range(5,13)],'max fraction',max(v[-1]for v in a))

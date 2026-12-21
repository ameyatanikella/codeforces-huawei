from pathlib import Path
import sys,csv,statistics as st
b=Path('bin/stride');d=Path(__file__).parent
if len(sys.argv)==1:
 # Only run the monitor copy with ROUTE_TL set. Clipping the packed
 # arrays would change the generated paths. Record their occupancy.
 s=(b/'gemwall.cpp').read_text()
 for a,x in [
 ('Yr Trellis{','static int rowsUsed,overflowRows;Yr Trellis{'),
 ('q>=K Zf choice[k][q]', 'q>=K Zf if(q==12288)overflowRows++;rowsUsed=max(rowsUsed,q+1);choice[k][q]'),
 ('fputs(buf.c_str(),stdout);', 'fprintf(stderr,"%d %d\\n",rowsUsed,overflowRows);fputs(buf.c_str(),stdout);')]:
  assert s.count(a)==1
  s=s.replace(a,x)
 (b/'gemcount.cpp').write_text(s)
else:
 tag=sys.argv[1]
 with (d/(tag+'_trellis.csv')).open('w',newline='') as g:
  w=csv.writer(g);w.writerow(['case','seed','peak','layers_above_12288'])
  rec=[]
  for v in csv.DictReader((d/(tag+'.csv')).open()):
   case,seed=v['case'],v['seed']
   peak,n=map(int,(b/tag/(case+'_'+seed+'_gem.log')).read_text().split())
   rec.append((peak,n));w.writerow([case,seed,peak,n])
 print('Trellis runs',len(rec),'active',sum(p>0 for p,n in rec),'largest',max(p for p,n in rec),'median',st.median(p for p,n in rec),'over',sum(n for p,n in rec))

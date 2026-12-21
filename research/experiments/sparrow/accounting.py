from pathlib import Path
import statistics as st,sys
d=Path('bin/sparrow')
def show(f,select):
 data=[]
 for p in (d/f).glob('*_account.log'):
  if select and int(p.name[1:3]) not in select:continue
  rows=[list(map(float,line.split()[1:]))for line in p.read_text().splitlines()if line.startswith('acct')]
  if len(rows)==4:data.append(rows)
 print(f,len(data),'aggregate timings in milliseconds')
 print('period Miter roots depth    ns   chain   in  apply   hist  evals   win   prec finish undo ok%  d2% d4% d7% old% retry% avgLen filter direct')
 def avg(a):return sum(a)/len(a)
 for phase in range(5):
  values=[[sum(r[j] for r in group)for j in range(31)] if phase==4 else group[phase]for group in data]
  a=list(map(avg,zip(*values)))
  def ms(j,k=8):return a[j]*k*1e-6
  if not a[1]:continue
  print('%4s %4.2f %5.1f %4.2f %5d %6.1f %4.1f %5.1f %4.1f %5.1f %5.1f %5.1f %5.2f %5.1f %3d %4.1f %3.1f %3.1f %4.1f %4.1f %4.1f %6.1f %6.1f'%(
   'all'if phase==4 else str(25*phase),a[0]*1e-6,a[1]*1e-3,a[3]/a[1],a[2]/a[1],ms(2,1),ms(5),ms(6),ms(8),a[10]/a[7],ms(12),ms(15),ms(22),ms(26),100*a[16]/a[1],*[100*a[j]/max(1,a[16]) for j in range(18,22)],100*a[23]/a[1],a[4]/a[3],ms(28,16)-ms(2,1),ms(30,1)))
if __name__=='__main__':show(sys.argv[1],list(map(int,sys.argv[2:])))

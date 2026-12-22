from common import *
def fmt():
 rows=list(csv.DictReader((k/'calendar_test.csv').open()))
 for m in range(5):
  x=[a for a in rows if int(a['method'])==m]
  assert len(x)==100
  def total(col):return sum(float(a[col]) for a in x)
  print(['raw','dual+tax','mass','fitted','dual'][m],int(round(total('agents'))),*['%.3f'%(total(c)/total('agents')*100)for c in ('one','five','ten')], 'brier %.4f loss %.4f recallStrong %.3f precisionStrong %.3f'%(total('brier')/total('agents'),total('nll')/total('agents'),total('true')/total('agents'),total('true')/max(1.,total('strong'))))
def fit():
 n='calendartrain'
 if not(g/n).exists():cc(n)
 directory=j/'schedules'
 for phase in ['train','test']:
  files=[str(directory/a['file'])for a in csv.DictReader((directory/(phase+'.csv')).open())]
  if phase=='train':
   assert len(files)==250
   data=sp.check_output([g/n],input='\n'.join(files),text=True)
   print('coefficients',data)
   assert len(data.split())==24 and all(math.isfinite(float(v))for v in data.split())
   where=k/'calendar_coef.txt'
   if where.exists():assert where.read_text()==data
   else:where.write_text(data)
  else:
   assert len(files)==100
   data=sp.check_output([g/n,where],input='\n'.join(files),text=True)
   (k/'calendar_test.csv').write_text('file,method,agents,one,five,ten,brier,nll,strong,true\n'+data)
 fmt()
if __name__=='__main__':fit()

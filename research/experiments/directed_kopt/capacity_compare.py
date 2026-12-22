from common import *
def results(s):
 f=k/('capacity'+s+'_cf.csv')
 return {r['family']:r for r in csv.DictReader(f.open())}
def compare(s):
 v=results(s)
 print('version',s or '07','profile steps_vs_07 accepted_% dscore_vs_07')
 for y,x in v.items():
  b=results('')[y];assert all(x[t]==b[t]for t in ('initial','valid'))
  print(y,'%+.1f%% %.2f%% %+.4f'%(100*(float(x['steps'])/float(b['steps'])-1),100*float(x['accepted'])/float(x['steps']),float(x['final'])-float(b['final'])))
if __name__=='__main__':
 for n in sys.argv[1:]or['','12','15']:compare(n)

from speed import *
from calibrate import *
import inspect
def calibrate_source(ver):
 n='testspeedpathlk'+ver
 assert (k/('capacity'+ver+'_cf.csv')).exists()
 name='calibration'+ver+'.csv'
 if (k/name).exists():return
 data=inspect.getsource(use).replace('def use(', 'def calibrate_one(').replace('write(n,make());cc(n)','cc(n)').replace('capacity_cf.csv','capacity'+ver+'_cf.csv').replace('calibration.csv',name)
 ns=globals();exec(data,ns)
 ns['calibrate_one'](n)
if __name__=='__main__':calibrate_source('23')

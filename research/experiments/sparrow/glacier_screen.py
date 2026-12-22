from workshop import *
from glacier_check import report
os.environ['PANEL']='1,3,5,7,11,13,17,20,22'
trial('iceValid','broad',1,['glacier:'+str(i+4096)for i in [0,21,22,137,154]],.49,4289911)
report(['iceValid'])
del os.environ['PANEL']
arms=[0,1,2,4,8,16,20,21,22,24,25,26,53,85,86,149,277,533]
trial('iceFirst','ascent',2,['glacier:'+str(i)for i in arms],1.61,6538219)
summary(['iceFirst'])
report(['iceFirst'])

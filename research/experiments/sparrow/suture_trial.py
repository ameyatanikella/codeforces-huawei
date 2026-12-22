from workshop import *
from suture_effect import report
os.environ['PANEL']='1,4,7,11,13,16,19,22'
trial('sutureValid','broad',0,['suture:'+str(4096+m)for m in [0,15,222,1471]],.51,25799312)
report(['sutureValid'])
os.environ['PANEL']='1,2,3,4,5,6,8,10,12,14,16,17,18,19,20,21,23,25'
trial('sutureQuick','pampas',0,['suture:'+str(8192+i)for i in range(17)],3.39,3177856)
summary(['sutureQuick'])
report(['sutureQuick'])

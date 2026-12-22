from workshop import *
from saddle_check import report
os.environ['PANEL']='1,4,7,11,13,16,19,22'
trial('saddleValid','broad',2,['saddle:'+str(4096+m)for m in [0,3,129,545,1059]],.47,778420)
report(['saddleValid'])
os.environ['PANEL']='1,2,3,4,5,6,8,10,12,14,16,17,18,19,20,21,23,25'
trial('saddleEarly','gully',0,['saddle:'+str(i)for i in [0,1,3,5,17,65,129,289,513,1025]],3.39,3140198)
summary(['saddleEarly'])
report(['saddleEarly'])

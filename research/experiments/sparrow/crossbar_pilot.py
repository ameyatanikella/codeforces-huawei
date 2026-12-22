from workshop import *
from crossbar_check import report
os.environ['PANEL']='1,4,7,9,11,13,15,17,19,22'
trial('crossbarTest','broad',0,['crossbar:'+str(4096+m)for m in [0,9,41,73,75,377,393]],.57,2739363)
report(['crossbarTest'])
os.environ['PANEL']='1,2,3,4,5,6,8,10,12,14,16,17,18,19,20,21,23,25'
trial('crossbarFirst','thicket',1,['crossbar:'+str(i)for i in [0,1,3,8,17,33,65,73,129,257,323]],3.39,5647379)
summary(['crossbarFirst'])
report(['crossbarFirst'])

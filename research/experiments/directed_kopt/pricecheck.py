from audit import *
if __name__=='__main__':
 write('pricecheck',harness(source('alpha')+source('pricecheck'),'checkNear()'))
 cc('pricecheck')
 v=run('pricecheck')
 print('forced comparisons',int(sum(x[0]for x in v)),'worst discrepancy',max(x[1]for x in v),'timing in ms',round(1000*st.median(x[2]for x in v),1),round(1000*max(x[2]for x in v),1))

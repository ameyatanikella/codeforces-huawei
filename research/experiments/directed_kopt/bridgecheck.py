from swing import *
def attachSplit(x):
 z=source('cover')
 y=z[:z.rindex('};')].replace('  gain=risk=0;change=0;','  gain=risk=0;change=0;prepValues();')+source('splice')+'};\n'
 assert x.count(z)==1
 return x.replace(z,y)
if __name__=='__main__':
 n='splitcheck'
 write(n,attachSplit(harness(swing()+source('bridgecheck'),'verifySplit()')))
 cc(n);r=run(n);print([int(x)for x in map(sum,zip(*r))])

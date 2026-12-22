from probe import *
def swing():
 z=code()
 a=z.index(' double kick=')
 b=z.index(' // Factor a donor path')
 return z[:a]+source('swing')+z[b:]
def probeBody():
 z=source('probe')
 a=z.index(' e.degree=')
 b=z.index(' auto restore=')
 z=z[:a]+''' e.mode=mode;e.degree=10;e.depth=37;e.margin=.42;
 e.repair=mode&256?2:0;
 if(mode&512)e.kick=.4;
 if(mode&1024)e.kick=.09;
 if(mode&2048)e.credit=.36;
 if(mode&4096)e.margin=.16;
'''+z[b:]
 return z.replace('if(!(mode&32))','if(mode&8192)')
if __name__=='__main__':
 n='lkswing'
 write(n,harness(swing()+probeBody(),'checkExchange()'));cc(n)
 runprobe(n,'swingA',[0,2,3,7,39,67,71,103,87,111,327,583,1095,2119,4167],.55)
 summary('swingA')

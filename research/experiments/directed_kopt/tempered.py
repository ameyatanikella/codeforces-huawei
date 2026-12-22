from onset import *
def temper():
 z=swing()
 pos=z.index(' int improve(');z=z[:pos]+source('tempered')+'};\n'
 assert z.count('if(d>expected)')==2
 return z.replace('if(d>expected)','if(d>expected&&!recent(*c.s))')
def tempBody():
 z=probeBody()
 i=z.index(' auto restore=');j=z.index(' auto&t=e.stats;',i)
 z=z[:i]+''' double after=s.F();
 double temperatures[]={0.,.022,.048,.078,.112,.17,.26,.38};
 e.temperature=temperatures[mode&7];e.mode=mode>>6;e.schedule=(mode>>3)&7;
 e.margin=.42;e.credit=.78;e.kick=e.mode&512?.42:.24;e.repair=e.mode&256?2:0;
 e.walk(s,r,elapsed()+atof(envs("WORK",".45")));
'''+z[j:]
 return z.replace('t.wins[0],t.wins[1],t.wins[2],t.wins[3]', 'e.accepted,e.uphill,e.recorded,e.restarts')
if __name__=='__main__':
 n='lktemp'
 write(n,harness(temper()+tempBody(),'checkExchange()'));cc(n)
 modes=[71*64+a for a in (0,1,2,3,4,5,6,7,18,20,35,51)]+[h*64+3 for h in (0,3,103,87,583)]
 run(n,'tempA',modes,.49,(24,34),1)
 show('tempA')

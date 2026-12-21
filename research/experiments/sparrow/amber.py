from falcon import *
def amber(z):
 z=z.replace('struct Relief{',(d/'amber.inc').read_text()+'\nstruct Relief{')
 z=z.replace(' relief.init();double adjustAt=.12;', ' relief.init();amber.init();double adjustAt=.12;')
 z=z.replace('   if(soft&&frac>=adjustAt){', '''   if(soft)amber.observe(s,iters,frac);
   if(soft&&frac>=adjustAt){''')
 z=z.replace('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit)
       +amber.fix(u,v,risk(u,v),frac,unit));''')
 z=z.replace('  limit=.70*unit;', '  limit=.70*unit;amber.project(frac);')
 z=z.replace('   if(rem+pressure*d+.72*scal<=bound)', '   if(rem+pressure*d+.88*scal<=bound)')
 z=z.replace('purse.reset();closeWindows();','fprintf(stderr,"amber %ld %ld %d\\n",iters,accepted,amber.n);purse.reset();closeWindows();')
 for x in ('project','fix','init','observe'):assert z.count('amber.'+x+'(')==1,x
 return z
if __name__=='__main__':(b/'amber.cpp').write_text(amber(falcon()))

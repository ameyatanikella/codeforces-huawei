from raven import *
def guide(z):
 z=raven(z)
 z=z[:z.index('// A poor transition can')]+(d/'guide.inc').read_text()+z[z.index('} relief;')+9:]
 z=z.replace('relief.init();double adjustAt=.12;','guide.init();').replace('reflect+=.25;adjustAt=frac;','reflect+=.25;guide.flip();guide.next=frac;')
 z=z[:z.index('   if(soft&&frac>=adjustAt)')]+'''   if(soft)guide.update(s,frac);
'''+z[z.index('   if(soft&&frac>=archStart'):]
 z=z.replace('relief.','guide.')
 z=z.replace(' double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];',''' double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];
  if(guide.strength&&(guide.mode&32768))z+=guide.rebate[x][y];''')
 z=z.replace('     double q=res[x]+bid[y];','     double q=res[x]+bid[y]-(guide.strength&&(guide.mode&32768)?guide.rebate[x][y]:0.);')
 assert 'guide.add' in z and 'guide.init' in z and 'guide.flip' in z
 return z
if __name__=='__main__':(b/'guide.cpp').write_text(guide(swift(rook())))

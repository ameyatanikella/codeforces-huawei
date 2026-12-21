from siskin import *
def beacon(z):
 z=z.replace('static inline bool quick(', (d/'beacon.inc').read_text()+'\nstatic inline bool quick(')
 z=z.replace(' const double curve=0.11,',' beacon.init();\n const double curve=0.11,')
 z=z.replace('int((r>>47)&7)<oldP&&recent.count>=4', 'int((r>>47)&7)<beacon.quick&&recent.count>=4')
 z=z.replace('oldP>int(r>>47&7)','beacon.quick>int(r>>47&7)')
 z=z.replace('int(a>>46&7)<oldP&&recent.count>=4', 'int(a>>46&7)<beacon.fan&&recent.count>=4')
 z=z.replace('  e=v;\n }\n int y=s.pos[v];','''  if(beacon.enter(u,v,s.at(x+1),v,true))e=v;
  else v=e&65535;
 }
 int y=s.pos[v];''')
 z=z.replace('  ref=id;e=v;', '''  if(beacon.enter(u,v,s.at(i),v,false))ref=id,e=v;
  else v=e&65535;''')
 z=z.replace('   layers=frac<.45?5:13;', '''   if(!(iters&8191))beacon.start(frac,flow.nov,flow.turn);
   layers=frac<.45?5:13;''')
 z=z.replace('  extension=recovery/invT;', '  beacon.hist=false;extension=recovery/invT;')
 z=z.replace('      tide.record(s);++accepted;', '      beacon.take(true);tide.record(s);++accepted;')
 z=z.replace('     accepted++;if(!win.total)', '     beacon.take(false);accepted++;if(!win.total)')
 z=z.replace('  accepted++;\n  if(!win.total','  beacon.take(false);accepted++;\n  if(!win.total')
 z=z.replace('tide.at-cell.when<4800','tide.at-cell.when<4800')
 z=z.replace('purse.reset();closeWindows();','beacon.show(iters,accepted);purse.reset();closeWindows();')
 assert z.count('beacon.show(iters')==1
 z=z.replace('   if(soft&&frac>=reflect', '''   if(beacon.mode&8388608)origin=.035;
   if(beacon.mode&16777216)stepK=invK=4;
   if(beacon.mode&33554432)recovery=1.53;
   if(soft&&frac>=reflect''')
 z=z.replace('  if(!active||recent.count<4)return 0;', '  if((beacon.mode&67108864)||!active||recent.count<4)return 0;')
 z=z.replace('  int tc=chronicle.moves','  int tc=chronicle.moves')
 assert z.count('beacon.enter')==2 and z.count('beacon.take(')==3 and 'beacon.start' in z
 z=z.replace('if(!(e>>16)&&beacon.quick>int(r>>47&7)&&recent.count>=4){','if(beacon.hist){')
 assert 'if(beacon.hist){' in z
 return z
if __name__=='__main__':
 z=beacon(linnet())
 assert z.replace('beacon.show(iters,accepted);','')==(b/'beacon.cpp').read_text()
 (b/'beaconStats.cpp').write_text(z)

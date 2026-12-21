from chronicle import *
def recipes(z):
 z=chron(z)
 z=z.replace('static bool retried;', (d/'ledger.inc').read_text()+'\nstatic bool retried;')
 z=z.replace('scene=atoi(envs("MODE","1"));','recipes.cfg=atoi(envs("MODE","1"));scene=(recipes.cfg&1)?5:0;if(recipes.cfg&512)scene|=16;')
 z=z.replace('mirror(s,win,shortlist);chronicle.index();','mirror(s,win,shortlist);chronicle.index();recipes.reset();')
 z=z.replace('Chronicle::Trio options[32]', 'Chronicle::Trio options[112]')
 z=z.replace('  if((scene&2)&&tc)', '  tc+=recipes.add(s,g,options+tc);\n  if((scene&2)&&tc)')
 z=z.replace('    turn(s,w,h,p);return true;', '    if(recipes.cfg&6)recipes.save(u,v,recipes.record(s,g,h));\n    turn(s,w,h,p);return true;')
 for mv,rem in [('more','remain'),('backup','credit')]:
  z=z.replace('if(chainStep(s,w,'+mv+','+rem+',price,pressure,depth-1))return true;','''auto endpoints=recipes.record(s,g,'''+mv+''');
   if(chainStep(s,w,'''+mv+','+rem+''',price,pressure,depth-1)){
    if((recipes.cfg&6)&&!(recipes.cfg&256))recipes.save(u,v,endpoints);
    return true;
   }''')
 z=z.replace('     prevDepth=fraction>=origin?layers:0;', '''     uint64_t key=0;Recipes::Skip*remember=nullptr;
     if(recipes.cfg&64){
      key=recipes.key(s,m);
      remember=&recipes.seen[(key*0x9e3779b97f4a7c15ull)>>49];
      if(remember->label==key&&accepted<remember->expire&&coin<=remember->gain+.20/invT)return;
     }
     prevDepth=fraction>=origin?layers:0;''')
 z=z.replace('      ++accepted;if(!win.total)offerBest(s);\n     }','''      ++accepted;if(!win.total)offerBest(s);
     }else if(remember)*remember={key,int(accepted)+(recipes.cfg&128?420:90),float(coin)};''')
 return z
if __name__=='__main__':(b/'recipes.cpp').write_text(recipes(s))

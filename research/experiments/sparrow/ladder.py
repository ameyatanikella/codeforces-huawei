from boundary import *
def ladder(z):
 z=z.replace('static bool retried;', (d/'ladder.inc').read_text())
 z=z.replace(' const double curve=0.11,',' ladder.init();\n const double curve=0.11,')
 z=z.replace('fraction=frac;', 'fraction=frac;ladder.stage=frac;')
 z=z.replace('extension=recovery/invT;', 'extension=recovery/invT;ladder.heat=1./(invT*scal);')
 z=z.replace(' if(depth==prevDepth)retried=false;', ''' if(ladder.shadow)ladder.levels++;
 if(depth==prevDepth)retried=false;''')
 z=z.replace('  const bool branch=depth&&!retried;','''  const bool branch=depth&&!retried;
  bool expand=depth&&!ladder.shadow&&ladder.out&&!(ladder.aux.next()&63);
  Ladder::Group cases;cases.active=expand;
  double floor0=-extension-.2*scal;''')
 z=z.replace('    turn(s,w,h,p);return true;', '''    if(ladder.shadow)ladder.margin=gain;
    turn(s,w,h,p);return true;''')
 z=z.replace('if(gain<=(branch?second:best)', 'if(gain<=(expand?floor0:branch?second:best)')
 z=z.replace('    // Pass the uncredited score down.', '''    if(expand){
     cases.add(h,val,gain,p,t<0);
     if(gain<=(branch?second:best))continue;
    }
    // Pass the uncredited score down.''')
 z=z.replace('    bound=max(bound,(branch?second:best)-ceiling);','    if(!expand)bound=max(bound,(branch?second:best)-ceiling);')
 z=z.replace('  if(more.b){','  if(expand&&more.b)ladder.sample(s,w,cases,g,room,price,pressure,depth);\n  if(more.b){')
 z=z.replace('   dead[arg1][arg2]=tick;', '   if(!ladder.shadow)dead[arg1][arg2]=tick;')
 z=z.replace(' purse.reset();closeWindows();',''' if(ladder.out){
  fprintf(stderr,"ladder %d %ld %ld\\n",ladder.ordinal,iters,accepted);
  fclose(ladder.out);ladder.out=nullptr;
 }
 purse.reset();closeWindows();''')
 assert z.count('expand?floor0:')==2 and 'ladder.sample(' in z and 'ladder.shadow)dead' in z and 'ladder.margin=' in z
 return z
if __name__=='__main__':(b/'ladder.cpp').write_text(ladder(seal(peregrine())))

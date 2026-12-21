from hawk import *
def dart(z):
 z=z.replace('static bool retried;', (d/'dart.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' dart.init();\n const double curve=0.11,')
 z=z.replace(' const int mode=1,width=4,bias=6;', ''' const int mode=dart.mode&4?2:dart.mode&8?4:1,width=dart.mode&16?1:dart.mode&32?2:dart.mode&64?7:4,bias=dart.mode&128?16:6;''')
 z=z.replace('tails[24][3],heads[24][3]', 'tails[24][4],heads[24][4]')
 z=z.replace(' turn(s,w,m,v);room-=v*pressure;',''' if(m.type)dart.turn4(s,w,m,v);else turn(s,w,m,v);
 room-=v*pressure;''')
 z=z.replace(' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,-1};
 if(m.type){
  cuts[1]=m.a+m.c+1-m.j;
  cuts[3]=m.c+1-(m.b-m.a);
 }
 tails[depth][3]=heads[depth][3]=-1;''')
 z=z.replace(' for(int t=0;t<3;t++){\n  int k=cuts[t];',' for(int t=0;t<3+int(m.type!=0);t++){\n  int k=cuts[t];')
 z=z.replace('for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++)','for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<4;j++)')
 z=z.replace('    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;', '    if(!m.type&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 z=z.replace(' turn(s,w,inv,-v);return false;',''' if(m.type){
  inv.type=2;inv.j=cuts[3];
  dart.turn4(s,w,inv,-v);
 }else turn(s,w,inv,-v);
 return false;''')
 z=z.replace('   if(!((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))continue;','''   if(!((rng.s&7)>=(dart.mode&256?7:dart.mode&512?4:1)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))continue;''')
 z=z.replace('  double d=deltaF(s,m,1,price);\n  if(soft){', '''  if(soft&&m.type==1&&!(dart.mode&1024)){
   m.type=2;m.b=m.a+1;m.j=m.c;
  }
  double d=deltaF(s,m,1,price);
  if(soft){
   if(m.type)dart.seen++;''')
 z=z.replace('    if(m.type||fraction<pivot)return;', '    if(m.type==1||fraction<pivot)return;')
 z=z.replace('    if(fraction>=origin+.01&&d+grant<=bump&&int((rng.s>>34)&15)<freq){','''    if(m.type){
     ++dart.eligible;
     if(fraction<(dart.mode&2048?.28:dart.mode&4096?.50:.06))return;
     if(dart.mode&8192)grant*=.56;
     if(dart.mode&16384)grant*=1.65;
     if(d+grant+1.8*scal<=bump)return;
     grant+=dart.credit(s,m);
    }else if(fraction>=origin+.01&&d+grant<=bump&&int((rng.s>>34)&15)<freq){''')
 z=z.replace('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant>bump&&(m.type?fourPrec(s,m):precedenceBlock(s,m))){
     if(m.type)dart.tried++;''')
 z=z.replace('      tide.record(s);++accepted;if(!win.total)offerBest(s);','''      if(m.type){++dart.kept;dart.check(s,win);}
      tide.record(s);++accepted;if(!win.total)offerBest(s);''')
 z=z.replace('    if(!m.type&&fraction>=pivot){','''    if(m.type==2&&!(dart.mode&32768))rescue(0);
    if(!m.type&&fraction>=pivot){''')
 z=z.replace(' purse.reset();closeWindows();',' dart.show(iters,accepted);purse.reset();closeWindows();')
 assert 'tails[24][4]' in z and '3+int(m.type!=0)' in z and 'dart.credit' in z and 'dart.kept' in z
 return z
if __name__=='__main__':(b/'dart.cpp').write_text(dart(hawk()))

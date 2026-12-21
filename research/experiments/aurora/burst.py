import os
os.environ['CHOICE']='current'
exec((Path(__file__).parent/'current_release.py').read_text())
# Early repairs are short. As acceptance wanes, switch to deeper
# repairs, while bounding the expense per failed extension.
inject('static bool chainStep(','''static int compactDepth,nearWidth;
static double fadeLoss;
static int lastTrial[505][505];''')
change('int v=w.delta(s,m,old,no);','''int v=w.delta(s,m,old,[&](int z){
  return room-pressure*z<-.44*scal-1.3*extension;
 });''')
change('int trials=span?nextK:0;','''int trials=span?(depth==prevDepth?nextK:nearWidth):0;''')
change(' const double lose=2.52;', ''' const double lose=2.52;
 const double factorR=atof(envs("GRANT",".81"));
 int expire=atoi(envs("EXPIRE","4")),small=atoi(envs("EARLY","3")),late=atoi(envs("LATE","5"));
 int spanR=atoi(envs("SPAN","5")),inside=atoi(envs("INSIDE","7")),margin=atoi(envs("MARGIN","8"));
 double sw=atof(envs("SW",".52"));''')
inject('   if(soft&&arch', '') if False else None
inject('   if(soft&&frac>=archStart','''   stepK=invK=frac<sw?small:late;
   nextK=stepK*spanR;nearWidth=stepK*inside;''')
change('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+factorR*grant>bump&&precedenceBlock(s,m)){
     int x=s.p[m.a],y=s.p[m.c];
     if(tick-lastTrial[x][y]<expire&&int((rng.s>>30)&15)<margin)return;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else lastTrial[x][y]=tick;')

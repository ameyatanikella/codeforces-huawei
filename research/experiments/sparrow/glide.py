from rook import *
def glide(z):
 z=z.replace('static bool retried;', (d/'glide.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' if(heat>.5&&N>=50)edgePrices', ' glide.mode=atoi(envs("MODE","1"));\n if(heat>.5&&N>=50)edgePrices')
 z=z.replace('const int mode=1,width=4,bias=6;', 'const int mode=(glide.mode&2)?3:1,width=4,bias=6;')
 z=z.replace('   if(!((rng.s&7)?braid', '''   if(glide.mode&60){if(!glide.attempt(s,rng,m,price))continue;}
   else if(!((rng.s&7)?braid''')
 z=z.replace('    if(m.type||fraction<pivot)return;', '''    if(m.type==1||fraction<pivot)return;
    if(m.type==2&&!(glide.mode&1))return;''')
 z=z.replace('     double opt=max({loss(m.a-1,m.b),loss(m.c,m.a),loss(m.b-1,m.c+1)});','''     double opt=m.type?max({loss(m.a-1,m.j),loss(m.j-1,m.a),loss(m.b-1,m.c+1),loss(m.c,m.b)}):max({loss(m.a-1,m.b),loss(m.c,m.a),loss(m.b-1,m.c+1)});''')
 z=z.replace('if(d+grant>bump&&precedenceBlock(s,m))','if(d+grant>bump&&(m.type?fourPrec(s,m):precedenceBlock(s,m)))')
 z=z.replace(' turn(s,w,m,v);room-=v*pressure;\n int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' if(m.type){applyMove(s,m);w.update(s,m,v);}else turn(s,w,m,v);
 room-=v*pressure;
 int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,0};
 if(m.type)cuts[3]=m.a+m.c+1-m.j;''')
 z=z.replace('if(L==m.a&&D-1==m.c&&C==cuts[1])', 'if(!m.type&&L==m.a&&D-1==m.c&&C==cuts[1])')
 z=z.replace(' turn(s,w,inv,-v);return false;', ''' if(m.type){inv.type=2;inv.b=cuts[3];inv.j=cuts[1];applyMove(s,inv);w.update(s,inv,-v);}
 else turn(s,w,inv,-v);return false;''')
 assert 'cuts[4]' in z
 return z
if __name__=='__main__':(b/'glide.cpp').write_text(glide(rook()))

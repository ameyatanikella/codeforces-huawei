from carrier import *
c=code.replace('  int a=0;double slot=-1e30;','''  bool circle=mode&512;
  if(mode&1024)circle=(r.next()&1);
  int a=0;double slot=-1e30;''')
c=c.replace('double z=adj[x][y]-adj[x][u]-adj[v][y]+.055*shock','double z=(circle?(mode&2048?.25:0.):1.)*adj[x][y]-adj[x][u]-adj[v][y]+(circle?.128:.055)*shock')
c=c.replace('  double delta=adj[x][y]', '  int hole=a;double refund=-adj[x][y];\n  double delta=adj[x][y]')
c=c.replace('     double diff=put+adj[v][right]', '     if(circle&&i<=hole&&j>=hole)continue;\n     double diff=put+adj[v][right]')
c=c.replace('     if(val<score-.55)continue;', '''     if(circle){
      double addGap=adj[x][p[i]]+adj[p[j-1]][y];
      double bonus=mode&4096?clamp(addGap,-.20,.20):0.;
      val+=refund+bonus;
      if(val<score-.55)continue;
      ll ob=po[j]-po[i],pb=pp[j]-pp[i];
      ll replace=po[i]*ph+(pp[n]-pp[j])*oh-po[i]*pb-(pp[n]-pp[j])*ob;
      ll bill=(po[hole]+(j<hole?oh-ob:0))*pb+(pp[n]-pp[hole]+(i>hole?ph-pb:0))*ob;
      double shift=((cash+replace+bill)-cost)*rate;
      val-=(mode&8192?.82:.28)*clamp(shift,-.48,2.);
      if(mode&16384){
       int k=hole+(j<hole?h-q:0);
       val-=.045*min(8,dist(p[i],k)+dist(p[j-1],k+q-1));
      }
     }
     if(val<score-.55)continue;''')
c=c.replace('   h=sz;n=N-h;', '   if(circle&&j<hole)hole+=h-sz;\n   h=sz;n=N-h;')
c=c.replace('noise=(mode&128?.03:.1)+temp*.55;', 'noise=(mode&128?.033:.085)+temp*.55;')
c=c.replace('temp=(mode&64?0.:.04)', 'temp=(mode&64?.018:.035)')
c=c.replace('-.015*moved','-.042*moved')
if __name__=='__main__':(b/'carrier2.cpp').write_text(probe(s,c,'static Carrier z;z.run(cur,rng,elapsed()+TL);'))

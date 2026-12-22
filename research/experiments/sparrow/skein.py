"""A rotation and a five-cut reconnection can leave the same repair
problem. Share the continuation search and roll either one back exactly."""
from workshop import *
import redwing
def make(z,m=None):
 live=m is None
 z=redwing.add(z)
 def sub(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,r)
 def modify(k,f,g):
  nonlocal z
  i=z.index(k);assert z[i:].count(f)==1,(k,f,z[i:].count(f));z=z[:i]+z[i:].replace(f,g)
 sub('static int tails[24][3],heads[24][3];','static int tails[24][5],heads[24][5],width0[24];')
 proto='static bool pursue(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth,const int*cuts,int ncut)'
 sub('struct Pentad{',proto+';\nstruct Pentad{\n CONF\n int visits=0;\n DIAG')
 idx=' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};'
 k=z.index(idx,z.index('static bool chainStep('))
 i=z.index(' int g=-1;double low=1e5;',k)
 j=z.index(' Move inv;inv.a=m.a;',i)
 end=z.index('// Track connections',j)
 assert z[k:i].strip()==idx.strip()
 z=z[:i]+''' if(pursue(s,w,m,room,price,pressure,depth,cuts,3))return true;
'''+z[j:end]+proto+'''{
 width0[depth]=ncut;
'''+z[i:j]+''' return false;
}
'''+z[end:]
 sub(' if(depth==prevDepth)retried=false;',' if(depth==prevDepth)retried=false,pentad.visits=0;')
 sub(' for(int t=0;t<3;t++){\n  int k=cuts[t];',' for(int t=0;t<ncut;t++){\n  int k=cuts[t];')
 sub('for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){','for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<width0[k];j++){')
 sub('if(L==m.a&&D-1==m.c&&C==cuts[1])continue;','if(ncut==3&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 sub('    auto reject=[&](int d){return total<=pressure*d;};','''    double debt=mode&&visits<((mode&64)?2:1)&&depth>0?extension+((mode&2)?.14:(mode&4)?.63:.35)*scal:0.;
    auto reject=[&](int d){return total+debt<=pressure*d;};''')
 sub('    int p[505],pos[505];\n    o=m.a;', '''    double cash=total-pressure*diff;
    bool partial=cash<=0.;
    if(partial&&(!depth||!debt))continue;
    if(partial&&!(mode&8)){
     double pot=0;
     for(int a=0;a<5;a++){
      int i=x[a],j=y[link[a]];
      if(i<N&&j<N){
       unsigned t=junction[i][j];
       pot=max(pot,res[i]+bid[j]-(t&524287)*.001*s.invQG+(t>>19)*.000002);
      }
     }
     if(cash+extension+min(.70*scal,pot*.82)<=0.)continue;
    }
    int p[505],pos[505];
    o=m.a;''')
 sub('    copy(p+m.a,p+m.c+1,s.p.begin()+m.a);','''    int undo[505];
    if(partial){
     ++visits;
     oldKey[depth-1]={s.cost,s.Gi,s.Ei};
     copy(s.p.begin()+m.a,s.p.begin()+m.c+1,undo+m.a);
    }
    copy(p+m.a,p+m.c+1,s.p.begin()+m.a);''')
 sub('    w.update(s,m,diff);\n    \n    return true;\n   }while(false);','''    w.update(s,m,diff);
    if(!partial){CLOSE return true;}
    int cuts[5];cuts[0]=m.a;
    for(int k=0;k<4;k++)cuts[k+1]=cuts[k]+v[k]-u[k];
    OPEN
    if(pursue(s,w,m,cash,price,pressure,depth-1,cuts,5)){
     SUCCESS
     return true;
    }
    copy(undo+m.a,undo+m.c+1,s.p.begin()+m.a);
    s.rebuild(m.a,m.c);s.cost-=m.dC;s.Gi-=m.dGi;s.Ei-=m.dEi;s.syncGE();
    w.update(s,m,-diff);
    UNDO
   }while(false);''')
 a='  if(pentad.choose(s,w,g,room,price,pressure,depth,options[63].j,options[63].i))return true;'
 sub(a,'  if((!(pentad.mode&16)||!more.b)&&(!(pentad.mode&32)||options[63].i>0)&&pentad.choose(s,w,g,room,price,pressure,depth,options[63].j,options[63].i))return true;')
 if live:
  sub(' propagateWindows();',' propagateWindows();pentad.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''auto &z=pentad;
 fprintf(stderr,"skein %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,z.open,z.close,z.score,z.undo0,z.verified);
 purse.reset();closeWindows();''')
 vals=dict(DIAG=(d/'skein_check.inc').read_text(),CLOSE='++close;test(s,w);',OPEN='++open;test(s,w);',SUCCESS='++score;test(s,w);',UNDO='++undo0;test(s,w);')
 for k,t in vals.items():
  assert z.count(k)==1,(k,z.count(k))
  z=z.replace(k,t if live else '')
 sub(' CONF',' int mode=0;' if live else ' static constexpr int mode='+str(m)+';')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for i in [0,1,4,17]:assert 'abort'not in make(dunlin(),i)
 save('skein',safe(make(dunlin())))

from vireo import *
from build import probe
def glen(z):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 sub(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',(d/'glen.inc').read_text()+'''
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){''')
 sub('  prepare(s,rng,l,r,rev);','''  prepare(s,rng,l,r,rev);
  prepG();
  Mask rest{};
  double ref=1.e-12,startF=s.F();
  bool outside=false;''')
 sub('      if(cost>high)high=cost,best=k,owner=j,id0=i;','''      ref=max(ref,cost);
      if(cost>high)high=cost,best=k,owner=j,id0=i,rest=tail,outside=false;''')
 sub('     unsigned h=t.hash^key[i];int b=', '''     double adjust=0;
     if(g>0&&g<=stopG&&((k+generation/units)&thin)==0&&!(settings&2097152)){
      bool isNew=!(tail.a==suffix.a&&tail.b==suffix.b);
      if(isNew&&(weigh||!(settings&4194304))&&(d>-.5||!(settings&8388608))){
       bool ok;
       double z0=finishG(i,tail,at+z.len,ok);
       if(weigh)adjust=weigh*max(-clip,z0-(ok?0.:.12));
       if(ok&&(settings&16777216)&&((proposed%113)==0||d+z0>high))checkG(s,rev,l,r,m,k,tail,j,i,d+z0);
       if(ok&&d+z0>high&&!(settings&4194304)){
        ++highs;high=d+z0;best=k;owner=j;id0=i;rest=tail;outside=true;
       }
      }
     }
     unsigned h=t.hash^key[i];int b=''')
 sub('double fit=d-ev*g+noise0[', 'double fit=d+adjust-ev*g+noise0[')
 sub('    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '''    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
    if((settings&2097152)&&((k+generation/units)&thin)==0){
     Mask a=t.rem;
     Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
     if((a.a!=suffix.a||a.b!=suffix.b)&&heads.count()<=stopG&&(t.value>-.5||!(settings&8388608))){
      bool ok;
      double z0=finishG(i,a,t.tm,ok);
      if(ok&&(settings&16777216)&&((proposed%113)==0||t.value+z0>high))checkG(s,rev,l,r,m,k,a,c.src,i,t.value+z0);
      if(ok&&t.value+z0>high){
       ++highs;high=t.value+z0;best=k;owner=c.src;id0=i;rest=a;outside=true;
      }
     }
    }''')
 sub('   int a=rev?r-pi[best+1]:l;', '''   while(rest)ids[++best]=rest.pop();
   if(best+1!=m)abort();
   int a=l;
   if(outside)above+=high>ref+1.e-11;''')
 sub('    if(scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','''    if(scoreF(p)>s.F()+1.e-12){
     s.init(p);offerBest(s);++moves;paid+=outside;
     sum+=s.F()-startF;if(outside)improvement+=s.F()-startF;
    }''')
 sub('    w.apply(cur,rng,TL*.98);','    w.startG();w.apply(cur,rng,TL*.98);w.showG();')
 return z
if __name__=='__main__':
 z=glen(vireo())
 (b/'glen.cpp').write_text(z)
 (b/'glenProbe.cpp').write_text(probe(z,'','static Band w;w.startG();w.apply(cur,rng,elapsed()+TL);w.showG();'))

"""A repair can address either of the two least valuable new joins.
Find the best two chains across both origins without doubling the
move budget. Remember the right gap for the reply archive."""
from workshop import *
def make(z,n=None):
 live=n is None
 def sub(a,t,k=1):
  nonlocal z
  assert z.count(a)==k,(a,z.count(a));z=z.replace(a,t)
 head='static int saddle;static ll holes,pairs,runner,firstChoice,secondChoice,moved,correct;\n'if live else f'static constexpr int saddle={n};\n'
 if live:
  sub(' propagateWindows();',' propagateWindows();saddle=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"saddle %ld %ld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,holes,pairs,runner,firstChoice,secondChoice,moved,correct);
 purse.reset();closeWindows();''')
 sub('static bool retried;',head+'static bool retried;')
 sub(' int g=-1;double low=1e5;', ' int g=-1,alt=-1;double low=1e5,other=1e5;')
 sub('  if(z<low)g=k,low=z;', '''  if(k==g||k==alt)return;
  if(z<low){other=low;alt=g;low=z;g=k;}
  else if(z<other){other=z;alt=k;}''')
 a=z.index('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);')
 c=z.index('  // Request u -> successor',a)
 uv=z[a:c];z=z[:a]+z[c:]
 sub('  int span=limit+n;', '''  int originGap=g,bestGap=g,backupGap=g;
  // Two edits with comparable estimated prices can require very
  // different third cuts. Spend some of the same budget at each.
  bool open=(saddle&1)&&alt>0&&
    (!(saddle&8)||depth==prevDepth)&&(!(saddle&16)||depth<prevDepth)&&
    ((saddle&2)||other-low<(saddle&4?.105:.34)*scal);
  TRACE0
  if(open&&(saddle&128)){
   if(((index^unsigned(tide.at*43))>>10)&1)g=alt;
   open=false;
  }
  for(int pass=0;pass<=int(open);pass++){
   if(pass){
    if((saddle&64)&&more.b)break;
    g=alt;TRACE1
   }
'''.replace('TRACE0','++holes;pairs+=open;'if live else '').replace('TRACE1','++runner;'if live else '')+uv+'  int span=limit+n;')
 sub('  int trials=span?nextK:0;', '''  int trials=span?nextK:0;
  if(open&&span)trials=pass?(saddle&256?0:saddle&512?16:10):
    (saddle&32?nextK:saddle&512?16:max(6,nextK-10));''')
 sub('  Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);','  Chronicle::Trio options[64];int tc=pass&&(saddle&1024)?0:chronicle.moves(s,g,options,scene);')
 sub('     if(branch)backup=more,second=best,credit=remain;', '     if(branch)backup=more,second=best,credit=remain,backupGap=bestGap;\n     bestGap=g;')
 sub('     backup=h;second=gain;credit=val;', '     backup=h;second=gain;credit=val;backupGap=g;')
 sub('  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);','''  }
  if(more.b){
   Reply::Trial way=reply.record(s,more,bestGap);''')
 sub('Reply::Trial way=reply.record(s,backup,g);','Reply::Trial way=reply.record(s,backup,backupGap);')
 if live:
  sub('    reply.write(reply.record(s,h,g));', '''    ++moved;
    if(g!=originGap)++secondChoice;else ++firstChoice;
    if((saddle&4096)&&!(moved&15)){
     if(g!=h.a&&g!=h.b&&g!=h.c+1)abort();
     auto a=s.p;
     rotate(a.begin()+h.a,a.begin()+h.b,a.begin()+h.c+1);
     ll gi,ei;fullGEi(a,gi,ei);
     if(gi!=s.Gi+h.dGi||ei!=s.Ei+h.dEi||fullCost(a)!=s.cost+h.dC)abort();
     ++correct;
    }
    reply.write(reply.record(s,h,g));''')
  sub('   Reply::Trial way=reply.record(s,more,bestGap);','   if(bestGap!=more.a&&bestGap!=more.b&&bestGap!=more.c+1)abort();\n   Reply::Trial way=reply.record(s,more,bestGap);')
  sub('    Reply::Trial way=reply.record(s,backup,backupGap);','    if(backupGap!=backup.a&&backupGap!=backup.b&&backupGap!=backup.c+1)abort();\n    Reply::Trial way=reply.record(s,backup,backupGap);')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 save('saddle',safe(make(dunlin())))
 for m in [1,3,5,17,65,129,257,513,1025]:
  z=make(dunlin(),m)
  assert 'abort();'not in z and 'saddle='in z

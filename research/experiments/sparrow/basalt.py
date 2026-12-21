"""Treat two exposed adjacencies as simultaneous repair obligations.
Generate triples using both, or scan a smaller second neighbourhood
and merge the best two candidates before the recursive continuation."""
from kagu import *
def seams(z,m=None):
 live=m is None
 def has(v):return live or m&v
 def sub(a,k):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,k)
 head=f'static constexpr int seamMode={m};'if not live else '''static int seamMode;
static ll openG=0,secondG=0,pairG=0,tryG=0,useG=0,winG=0,closedG=0,verifiedG=0;'''
 if live:
  sub(' propagateWindows();',' propagateWindows();seamMode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"basalt %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,openG,secondG,pairG,tryG,useG,winG,closedG,verifiedG);purse.reset();closeWindows();''')
 sub('static bool retried;',head+'\nstatic bool retried;')
 sub(' int g=-1;double low=1e5;', ' int g=-1,other=-1;double low=1e5,alt=1e5;')
 rank='''  if(k==g||k==other)return;
  if(z<low){alt=low;other=g;g=k;low=z;}
  else if(z<alt){alt=z;other=k;}'''
 if has(256):rank='''  if((seamMode&256)&&w.total)z-=min(.55*scal,pressure*.4*(w.D[k]+w.D[k-1]));
'''+rank
 sub('  if(z<low)g=k,low=z;',rank)
 i=z.index('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);')
 b0=z.index('  // Request u -> successor',i);j=z.index('  int span=limit+n;',b0)
 decl=z[i:b0];prefix=z[b0:j]
 more='''  int principal=g,bestG=g,backupG=g;
  bool dual=other>0&&(seamMode&8||alt<-.055*scal||alt<low+.13*scal);
  if(seamMode&128)dual=dual&&depth==prevDepth;'''
 if live:more+='\n  ++openG;secondG+=dual;'
 if has(2):
  more+='''
  for(int roundG=0;roundG<2;roundG++){
   if(roundG){
    if(!(seamMode&2)||!dual||((seamMode&4)&&more.b))break;
    g=other;'''
  if live:more+='++tryG;'
  more+=''' 
   }
  '''
 z=z[:i]+prefix+more+'\n'+decl+z[j:]
 line='  tc=reply.entries(s,g,options,tc);'
 edit=''
 if live:edit+='\n  int normalG=tc;'
 if has(2):edit+=''' 
  if(roundG)trials=seamMode&32?0:seamMode&16?nextK:10;'''
 if has(1):
  edit+='''
  // With the cut at g and the other damaged boundary fixed, the
  // order of the third cut decides which pair of new arcs is possible.
  if((seamMode&1)&&dual&&g==principal){
   int x=s.p[other-1],y=s.p[other];
   auto both=[&](int a,int b,int c){
    if(a==b||b==c||a==c||tc>=60)return;
    if(a<b?(a<c&&c<b):(c<b||c>a))return;
    options[tc++]={a,b,c};
   };
   int widthG=seamMode&512?5:2;
   for(int h=0;h<widthG;h++){
    if(h<PREFN[u])both(g,s.pos[PREF[u*24+h]&65535],other);
    if(h<nr[v])both(s.pos[invQ[v][h]]+1,g,other);
    if(h<PREFN[x])both(g,other,s.pos[PREF[x*24+h]&65535]);
    if(h<nr[y])both(other,g,s.pos[invQ[y][h]]+1);
   }'''
  if live:edit+='\n   pairG+=tc-normalG;'
  edit+='\n  }'
 sub(line,line+edit)
 if live:
  line='   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;'
  sub(line,'''   bool jointG=t<0&&~t>=normalG;
   if((seamMode&16384)&&(jointG||roundG)){
    Move test=h;deltaBlock(s,test);
    if(h.dC!=test.dC||h.dGi!=test.dGi||h.dEi!=test.dEi||!(L<C&&C<D)||!(g==L||g==C||g==D))abort();
    if(jointG&&!(other==L||other==C||other==D))abort();
    ++verifiedG;
   }
'''+line)
  sub('    reply.write(reply.record(s,h,g));','    ++closedG;winG+=roundG;useG+=jointG;\n    reply.write(reply.record(s,h,g));')
 if has(2):
  sub('     if(branch)backup=more,second=best,credit=remain;', '     if(branch)backup=more,second=best,credit=remain,backupG=bestG;\n     bestG=g;')
  sub('     backup=h;second=gain;credit=val;', '     backup=h;second=gain;credit=val;backupG=g;')
  sub('  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);','  }\n  if(more.b){\n   Reply::Trial way=reply.record(s,more,bestG);')
  sub('    Reply::Trial way=reply.record(s,backup,g);','    Reply::Trial way=reply.record(s,backup,backupG);')
 else:
  sub('  int principal=g,bestG=g,backupG=g;', '  int principal=g;')
 assert z.count('{')==z.count('}')
 return z
def coquette():return seams(kagu(),1)
def bluebird():return seams(kagu(),3|4)
def shrikelet():return seams(kagu(),3|32|256|8)
if __name__=='__main__':
 for n in sys.argv[1:]or ['basalt']:
  z=seams(kagu())if n=='basalt'else globals()[n]()
  if n!='basalt':assert '++openG'not in z and 'envs("MODE"'not in z
  print(n,len(z),flush=True)
  if 'inspect'not in os.environ:
   if n=='basalt':(b/'basalt.cpp').write_text(z)
   else:squeeze(n,z,565,67400)

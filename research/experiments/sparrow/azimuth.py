"""Bidirectional pricing on one path. Evaluate reversed positions using
the same current prefix arrays, exchange the two endpoint responsibilities
and keep both opportunity lists alive between physical reversals."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 def part(a,c,fn):
  q=z.index(a)
  old=z[q:z.index(c,q)]
  sub(old,fn(old))
 def rank(t):
  t=t.replace('static void rerank(const State&s,int u){\n int i=s.pos[u],count=0;', '''template<bool rev=false>
static void rerank(const State&s,int a){
 int count=0;''')
  t=t.replace(' int*row=PREF.data()+24*u;\n for(int v:preferred[u]){\n  int j=s.pos[v],p=s.at(j-1);', ''' int*row=rev?rose.sorted[a]:PREF.data()+24*a;
 int degree=rev?nr[a]:PREFN[a];
 for(int j0=0;j0<degree;j0++){
  int u=rev?rose.raw[a][j0]:a,v=rev?a:preferred[a][j0];
  int i=s.pos[u],j=s.pos[v],p=rev?s.at(i+1):s.at(j-1);''')
  t=t.replace('lost=sv(p,v)*s.invQG-0.002*rv(p,v);','lost=rev?sv(u,p)*s.invQG-.002*rv(u,p):sv(p,v)*s.invQG-.002*rv(p,v);')
  t=t.replace('penV<=penU?2:1)<<16)|v;', 'penV<=penU?2:1)<<16)|(rev?u:v);')
  t=t.replace('lost-res[p]', 'lost-(rev?bid[p]:res[p])')
  t=t.replace('(1-gammaX)*bid[v]*alpha', '(1-gammaX)*(rev?res[u]:bid[v])*alpha')
  t=t.replace('trust[p]', 'trust[rev?u:p]').replace('v==preferred[u].front()', 'j0==0')
  t=t.replace('  double place=', '  if(rev){swap(du,dv);swap(pu,pv);}\n  double place=')
  return t.rstrip()[:-1]+'''
 if(rev&&(rose.mode&2)){
  for(int j=0;j<count;j++)invQ[a][j]=row[j]&65535;
 }
 CHECK
}
'''
 header='''static int invK,invQ[505][12],nr[505];
// Convert a request for a predecessor into a forward edge. A linked
// list from a previous route can supply the choice from either end.
struct Rose{
 int mode=0,raw[505][12],sorted[505][12];
 int proportion=0;
 DIAG
 bool other(uint64_t z,bool fan)const{
  if(!(mode&1)||((mode&16)&&fan)||((mode&32)&&!fan))return false;
  return int(z>>12&15)<proportion;
 }
 int pick(int v,int t,const State&s)const{
  int h=parent[v][t];
  return h;
 }
} rose;
'''
 # predecessor table lives below the proposal functions in the parent.
 header=header.replace(' int proportion=0;', ' int proportion=0,parent[505][16];')
 if live:
  header=header.replace('DIAG','ll tested=0,asks=0,uses=0,lists=0,changed=0;')
  sub(' propagateWindows();',' propagateWindows();rose.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &rs=rose;
 fprintf(stderr,"rose %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,rs.tested,rs.asks,rs.uses,rs.lists,rs.changed);
 purse.reset();closeWindows();''')
 else:
  header=header.replace('DIAG','').replace(' int mode=0,raw',f' static constexpr int mode={m};int raw')
 sub('static int invK,invQ[505][12],nr[505];\n','')
 part('static void rerank(', 'static double initialExtraPrice',rank)
 sub(' CHECK\n}', ''' if(rev){
  ++rose.lists;rose.changed+=degree&&(row[0]&65535)!=rose.raw[a][0];
  if(rose.mode&32768)for(int j=0;j<degree;j++){
   ++rose.tested;
   int u=row[j]&65535;
   if(u==a||u>=N||!canBeAdj(u,a)||((j>0)&&key[j]>key[j-1]))abort();
   for(int k=0;k<j;k++)if((row[k]&65535)==u)abort();
  }
 }
}'''if live else '}')
 sub('static double rent;',header+'\nstatic double rent;')
 sub('  nr[v]=n;', '''  nr[v]=n;
  for(int j=0;j<n;j++)rose.raw[v][j]=rose.sorted[v][j]=invQ[v][j];''')
 sub('int v=recent.next[u][t];if(v>=0)parent[v][t]=u;\n  }\n }','''int v=recent.next[u][t];if(v>=0)parent[v][t]=u;
  }
  if(rose.mode&1)memcpy(rose.parent,parent,sizeof parent);
 }''')
 sub('     rerank(s,u);','''     rerank(s,u);
     if(rose.mode&&!(rose.mode&64)){
      rerank<true>(s,(u+N/2)%N);
      if(!(rose.mode&128))rerank<true>(s,(u+N/2+1)%N);
     }''')
 sub('   oldP=3+(frac<.45?-1:1)*1;', '''   oldP=3+(frac<.45?-1:1)*1;
   rose.proportion=frac<(rose.mode&256?.43:.05)?0:rose.mode&4?3:rose.mode&8?13:8;''')
 # Choose an archive predecessor with the same lifetimes and slot
 # distribution as an archive successor. Keep the original block lengths.
 for wide in (False,True):
  p0=' int i=s.pos[u]+1,e=tableQ'if wide else ' int id=0,x=s.pos[u],e=tableQ'
  p1=' int j=s.pos[v];if(i=='if wide else ' int y=s.pos[v];'
  start=z.index(p0);segment=z[start:z.index(p1,start)]
  dec=segment[:segment.index(' if(int(')]
  arr=segment[len(dec):]
  a='a' if wide else 'r'
  flag='true' if wide else 'false'
  text=dec+''' if(rose.other(RND,WIDE)){
  DIAG
  int target=u;
  if(int(RND>>SHIFT&7)<oldP&&recent.count>=4&&!(rose.mode&512)){
   SELECT
  }else{
   if(!nr[target])return false;
   e=rose.sorted[target][slotsQ[nr[target]][RND>>35&31]];
   u=e&65535;
  }
  v=target;PLACE
  COUNT
 }else '''+arr.lstrip()
  text=text.replace('RND',a).replace('WIDE',flag).replace('SHIFT','46'if wide else '47')
  text=text.replace('DIAG','++rose.asks;'if live else '').replace('COUNT','++rose.uses;'if live else '')
  text=text.replace('SELECT','''u=rose.parent[target][(a>>56)*recent.count>>8];
   if(u<0)return false;e=u;'''if wide else '''id=((r>>56)*recent.count)>>8;
   u=rose.parent[target][id];
   if(u<0||s.at(s.pos[u]+1)==target){
    id=int((r>>4&255)*recent.count)>>8;u=rose.parent[target][id];
    if(u<0)return false;
   }
   e=u;''')
  text=text.replace('PLACE','i=s.pos[u]+1;'if wide else 'x=s.pos[u];')
  sub(segment,text)
 if not live:assert 'abort();'not in z and 'fprintf(stderr'not in z
 return z
if __name__=='__main__':save('azimuth',safe(make(dunlin())))

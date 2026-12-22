"""Interventions shared by the randomized cohort and its releases.
Each alteration has an explicit off state. No switch in a release."""
axes=['intact','hinged','retry','center','quotas','aging','shelter','react','shared','gaps','widen']
def make(z,bits=None,shift=5):
 def sub(a,t,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,t)
 live=bits is None
 def on(a):return live or a in bits
 def enabled(a):
  return 'cord.pick('+str(shift+axes.index(a))+')'if live else 'true'
 if on('intact'):
  sub('static int coalFwd[505],coalBwd[505];','''static int coalFwd[505],coalBwd[505];
static int coalRank[505];
static inline int intact(const State&s,int x,int dir){
 int k=dir==1?coalFwd[x]:coalBwd[x];
 if(!'''+enabled('intact')+'''||k==1)return k;
 int age=1,at=s.pos[x];
 while(age<k&&unsigned(at+age*dir)<unsigned(N)&&coalRank[s.p[at+age*dir]]==coalRank[x]+age*dir)++age;
 return age;
}''')
  sub('    coalFwd[s.p[k]]=i-k+1;','    coalFwd[s.p[k]]=i-k+1;coalRank[s.p[k]]=k;')
  sub(' swap(coalFwd,coalBwd);',' swap(coalFwd,coalBwd);for(int i=0;i<N;i++)coalRank[i]=N-1-coalRank[i];')
  sub('side?coalFwd[v]:coalBwd[u]', 'side?intact(s,v,1):intact(s,u,-1)',2)
  sub('h=max(0,i-coalBwd[a]),k=min(N,j+coalFwd[b]);','h=max(0,i-intact(s,a,-1)),k=min(N,j+intact(s,b,1));')
 if on('hinged'):
  # The proposed end falls too far outside its allowed interval.
  # Try the opposite end with the same chosen pair and number of trials.
  text='if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)'
  sub(text+'return false;',text+'{if(!'+enabled('hinged')+')return false;side=!side;'+text+'return false;}')
  text='if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))'
  sub(text+'return false;',text+'{if(!'+enabled('hinged')+')return false;side=!side;'+text+'return false;}')
 if on('retry'):
  sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  int pat=(a>>56)*recent.count>>8;
  v=recent.next[u][pat];
  if('''+enabled('retry')+'''&&(v<0||s.at(i)==v))v=recent.next[u][recent.alternative(u,pat,(a>>4)&255)];
  if(v<0)return false;''')
 if on('center'):
  # Search to *both* sides of the first cut, alternating by distance.
  # Boundaries near the first/last slot fill the remaining capacity.
  sub('  int w=k+(side?t:-t);','''  int w=k+(side?t:-t);
  if('''+enabled('center')+'''){
   int step=(t+1)>>1,inside=min(k-mn,mx-k);
   w=k+(t<=2*inside?((side==(t%2==1))?step:-step):((k-mn<mx-k)?1:-1)*(t-inside));
   if(t>mx-mn)break;
  }''')
 if on('quotas'):
  sub(' double boundary=-0.9926;',' double common=-0.9926,quota[4]={-.9926,-.9926,-.9926,-.9926};')
  sub('  bool accept=key>=boundary;', '''  double &boundary='''+enabled('quotas')+'''?quota[(m.dC>0)+2*((c-a)*7>N)]:common;
  bool accept=key>=boundary;''')
 if on('aging'):
  # Previously every failed chain forbade all smaller offers until a
  # cliff edge. Gradually return the same endpoints to the walk.
  sub('room<=cell.room+.024*scal','room<=cell.room+(.024-('+enabled('aging')+'?.38*(tide.at-cell.when)/4800.:0.))*scal')
 if on('shelter'):
  sub('   double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});','''   double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    if('''+enabled('shelter')+'''){
     // Do not give a move full credit for a difficult edge if a
     // second edge would have to be repaired to afford it.
     double a=weak(xi,yj),b=weak(xj,yk),c=weak(xk,yi);
     opt-=.40*max(0.,a+b+c-opt-min({a,b,c}));
    }''')
 if on('react'):
  # As the target cools, reserve some expensive deeper attempts for
  # periods where the best legal answer has stopped changing.
  sub(' double nextMerge=.625;', ' double nextMerge=.625;double highMark=-1e90;int unmoved=0;')
  sub('   layers=frac<.44?12:12;', '''   layers=frac<.44?12:12;
   if('''+enabled('react')+'''&&!(iters&8191)){
    if(BEST_F>highMark+1.e-11)highMark=BEST_F,unmoved=0;else ++unmoved;
    bool stale=unmoved>=8;
    recovery=stale?2.15:1.37;limitR=stale?.50:.31;nextK=stale?38:26;
   }''')
 if on('shared'):
  # A current closing arc with an archived source can also take
  # the maximal adjacent run to which both paths still agree.
  sub(' int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;', ''' if('''+enabled('shared')+'''&&!(e>>16)&&int(a>>46&7)<oldP&&recent.count>=4){
  int idx=(a>>56)*recent.count>>8;
  if(recent.next[u][idx]==v){
   gap=1;
   if(side){while(j+gap<N&&recent.next[s.p[j+gap-1]][idx]==s.p[j+gap])++gap;}
   else while(i>gap&&recent.next[s.p[i-1-gap]][idx]==s.p[i-gap])++gap;
  }
 }
 int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;''')
 if on('gaps'):
  # Try a second cut at an independently observed stable run length
  # once distances of one or two have already been inspected.
  sub('   int gap=len;','''   int gap=len;
   if('''+enabled('gaps')+'''&&t>=0&&len==2&&i>0&&j<N)
    gap=max(2,min(12,max(coalBwd[s.p[i-1]],coalFwd[s.p[j]])));''')
 if on('widen'):
  sub('chronicle.active=mobility>.26*N*N&&M<2*N;', 'chronicle.active=('+enabled('widen')+'?mobility>.105*N*N&&M<5*N:mobility>.26*N*N&&M<2*N);')
 return z
def verify():
 from workshop import dunlin
 z=dunlin();assert make(z,[])==z
 for x in axes:assert make(z,[x])!=z
 u=make(z);assert u.count('{')==u.count('}')
 for i in range(5,16):assert 'cord.pick('+str(i)+')'in u
 print('Structural axes and sources verified',len(axes))
if __name__=='__main__':verify()

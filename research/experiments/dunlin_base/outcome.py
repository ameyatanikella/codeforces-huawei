"""Learn endpoints from the complete successful sequence of repairs."""
from lab import *
def build(z,m=None):
 live=m is None
 def sub(a,r,k=1):
  nonlocal z
  assert z.count(a)==k,(a,z.count(a));z=z.replace(a,r)
 def need(b):return live or m&b
 text='''struct Recall{
 FLAGS
 struct End{
  int next=-1,alt=-1,when=0;
  void remember(int x){
   if(x!=next)alt=next;
   next=x;when=tide.at;
  }
 } before[505],after[505];
 void learn(int i,int j,int x,int y){
  if(mirrored)swap(i,j),swap(x,y);
  after[i].remember(y);before[j].remember(x);
 }
 int offer(const State&s,int g,Chronicle::Trio*opt,int tc){
  if(!(mode&2))return tc;
  int u=s.p[g-1],v=s.p[g];
  End &left=mirrored?after[v]:before[v],&right=mirrored?before[u]:after[u];
  int late=mode&32?4800:mode&64?600:500000;
  if(!left.when||!right.when||tide.at-min(left.when,right.when)>late)return tc;
  int stop=tc;
  auto add=[&](int i,int j,int k){
   if(tc>=57||i<=0||j>=N||i==j||k==i||k==j||k<0||k>N)return;
   if(i<j?(i<k&&k<j):(k<j||k>i))return;
   int a=min({i,j,k}),b=max({i,j,k});
   for(int q=tc-1;q>=0;q--){
    auto h=opt[q];
    if(i+j+k==h.i+h.j+h.k&&min({h.i,h.j,h.k})==a&&max({h.i,h.j,h.k})==b)return;
   }
   opt[tc++]={i,j,k};
   AUDIT
  };
  int x=left.next,y=right.next;
  if(mode&8){
   if(x==u)x=left.alt;
   if(y==v)y=right.alt;
  }
  int i=x<0?0:s.pos[x]+1,j=y<0?N:s.pos[y];
  if(i!=g&&j!=g){
   if(j<N)add(g,j,i);
   else if(i)add(i,g,j);
  }
  if(mode&16&&tc==stop){
   if(y>=0&&j!=g&&y!=u){add(g,j,j+1);add(g,j,g-1);}
   if(i&&i!=g&&x!=v){add(i,g,i-1);add(i,g,g+1);}
  }
  return tc;
 }
} remembered;
'''
 log=lambda v:v if live else ''
 text=text.replace('FLAGS','int mode=0;long long complete=0,different=0,persistent=0,hints=0,used=0,checked=0,moved=0;'if live else 'static constexpr int mode='+str(m)+';')
 text=text.replace('AUDIT',log('''++hints;
   if(mode&32768&&!(hints&255)){
    if(a<0||a>=b||b>N)abort();
    auto p=s.p;
    int mid=i+j+k-a-b;
    if(a>=mid||mid>=b)abort();
    rotate(p.begin()+a,p.begin()+mid,p.begin()+b);
    auto adj=[&](int q,int r){
     int w=s.p[q-1];
     auto t=find(p.begin(),p.end(),w);
     if(t==p.end()||(r==N?t+1!=p.end():(t+1==p.end()||*(t+1)!=s.p[r])))abort();
    };
    adj(i,j);if(k)adj(k,i);
    ++checked;
   }'''))
 sub('struct Reply{',text+'struct Reply{')
 sub(' void write(Trial u){',''' void write(Trial u,const State&s){
  if(remembered.mode){
   int x=s.at(s.pos[u.j]-1),y=s.at(s.pos[u.i]+1);
   if(x!=u.i){
    REPORT
    if(remembered.mode&2)remembered.learn(u.i,u.j,x,y);
    if(remembered.mode&1)u.x=x,u.y=y;
   }else if(remembered.mode&4)return;
  }'''.replace('REPORT',log('++remembered.complete;remembered.different+=x!=u.x||y!=u.y;remembered.persistent+=x==u.x&&y==u.y;')))
 sub('reply.write(way);','reply.write(way,s);',2)
 a='    reply.write(reply.record(s,h,g));\n    turn(s,w,h,p);return true;'
 sub(a,'''    auto completed=reply.record(s,h,g);
    CHECK
    turn(s,w,h,p);reply.write(completed,s);return true;'''.replace('CHECK',log('remembered.used+=t< -stopOld;')))
 sub('  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  CHECK
  tc=remembered.offer(s,g,options,tc);'''.replace('CHECK',log('int stopOld=tc;')))
 if live:
  sub(' propagateWindows();',' propagateWindows();remembered.mode=atoi(envs("STUDY","0"));')
  sub('purse.reset();closeWindows();','''auto &rp=remembered;
 fprintf(stderr,"outcome %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,rp.complete,rp.different,rp.persistent,rp.hints,rp.used,rp.checked);
 purse.reset();closeWindows();''')
 return z
def stats(tag):
 rows=read([tag])
 for n in sorted(next(iter(rows.values()))):
  if not n.startswith('outcome:'):continue
  values=[list(map(int,next(t for t in (g/key/(c+'_'+n+'.log')).read_text().splitlines()if t.startswith('outcome ')).split()[1:]))for key,c in rows]
  steps,ac,complete,changed,persist,hints,used,checks=map(sum,zip(*values))
  assert complete==changed+persist and hints>=used
  print(n,'different',round(changed/max(1,complete),3),'hints',hints,'won',used,'verified',checks)
if __name__=='__main__':
 new('outcome',build(base()));compile_all('outcome')
 trial('outcomeProof','one',0,['outcome:'+str(32768+j)for j in [2,3,5,10,16+2,27,35,66]],.73,356754,[1,2,4,6,10,14,17,18,22])
 stats('outcomeProof')
 trial('outcome_a','one',0,['outcome:'+str(j)for j in [0,1,2,3,4,5,7,10,11,18,19,27,34,43,66,75]],2.55)
 stats('outcome_a');report(['outcome_a'])

"""Apply structural changes to the verified submitted v36d search."""
import json
source37=Path('../../sources/former_names/solver_v36d.cpp')
origin=json.loads(Path('v36d.lock.json').read_text())
assert hashlib.sha256(Path('../../../versions/compact/v36d.cpp').read_bytes()).hexdigest()==origin['sha256']=='34be5b0d98f0be161b0d23dfd6b985b94bd02af52e39f978e5930240fbd3a372'
assert hashlib.sha256(source37.read_bytes()).hexdigest()==origin['published_source']=='0c065bd478d8da04511645666fa23359eb93c29f8b98739abc60022727194e54'
s=source37.read_text()
rep('Routing v36d.', 'Routing v37.')
exec(open('timeguard.py').read())
reserve_time()
def contact_lists(beta=.4,incoming=.4,influence=0.,renew=False):
    global s
    add('static void makeCandidates(){',inc('common_bill')+'\n'+inc('../v37/joint_lists'))
    cut(' for(int a=0;a<N;++a){\n  auto&row=preferred[a];',' PREF.assign((size_t)N*24,0);',f''' combineFee.init();
 for(int a=0;a<N;++a)preferred[a]=contacts.best(a,false,24,N>=50?{beta}:0.);
''')
    cut('  int n=0;double rank[12];','  nr[v]=n;',f'''  auto best=contacts.best(v,true,12,{incoming});
  int n=best.size();copy(best.begin(),best.end(),invQ[v]);
''')
    if influence:
        add('  int k=count++;\n  while(k&&key[k-1]<value){',f'''  value-={influence}*min(2.,contacts.increment(u,v)*r);''')
    if renew:
        rep(' if(invK&&N>=50)prepareIncoming();',''' if(invK&&N>=50){makeCandidates();prepareIncoming();}''')

def meeting(grant=2,period=16,internal=False):
    # Align two shortlisted endpoints at any cut between them. Reuse the
    # v36d independent block search separately at each eligible position.
    rep('double coin,double scatter,unsigned seed,Pick&ans){',
        'double coin,double scatter,unsigned seed,Pick&ans,int x=-1,int y=-1){')
    rep('   for(int shift=0;shift<=min(n-1,extent);shift++){','''   int a=x<0?0:side?y-h:h-1-x;
   int b=x<0?min(n-1,extent):a;
   for(int shift=a;shift<=b;shift++){''')
    extra='++first;--last;' if internal else ''
    add(' bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){',
       ''' // For a fixed u -> v search all possible meeting slots at once.
 // The same draw and endpoint pair price every candidate. Any direct
 // successor of u crossed to the left would be stranded before u, and
 // any crossed predecessor of v would land after v.
 bool meet(const State&s,const WindowPenalty&w,int u,int v, double price,double pressure,
           double coin,double noise,unsigned seed,Pick&ans){
  int x=s.pos[u],y=s.pos[v];
  int first=max({x+1,lo[u]-7,lo[v]-8}),last=min({y,hi[u]+9,hi[v]+8});
  if(x+1>=y||first>last)return false;
  for(int z:succ[u])last=min(last,s.pos[z]);
  for(int z:pred[v])first=max(first,s.pos[z]+1);
  '''+extra+'''
  for(int h=first;h<=last;h++)choose(s,w,h,price,pressure,coin,noise,seed,ans,x,y);
  return ans.mid!=0;
 }''')
    rep('  if(!choose(s,w,h,price,pressure,coins[seed&4095]/invT,heat/invT,seed,a))return false;',
        '''  double coin=coins[seed&4095]/invT;
  if(r.range('''+str(period)+''')<'''+str(grant)+'''){
   for(int q=0;q<4;q++){
    int u=q?r.range(N):s.p[h-1],k=min(PREFN[u],12);
    if(!k)continue;
    int v=PREF[24*u+r.range(k)]&65535;
    if(s.pos[u]+1>=s.pos[v])continue;
    meet(s,w,u,v,price,pressure,coin,heat/invT,seed,a);break;
   }
  }
  if(!a.mid&&!choose(s,w,h,price,pressure,coin,heat/invT,seed,a))return false;''')

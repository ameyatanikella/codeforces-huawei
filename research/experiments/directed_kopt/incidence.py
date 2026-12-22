from rank import rank_code,process
from common import *
from audit import harness
from balanced_clock import test
def checker():
 z=base()
 stub=z[z.index('static vector<vector<int>>preferred;'):z.index('static void edgePrices(')]
 return harness(stub+source('adjacency')+r"""
static int checkPair(){
 vector<int>p(N);for(auto&u:p)u=readInt()-1;
 if(!validOrder(p))abort();
 incident.init();slotPrices();
 int brute=0,relax=0,arcs=0;
 ll value[505]={};
 for(int i=0;i<N;i++)for(int j=0;j<i;j++){
  int a=p[j],b=p[i];ll v=max(0LL,O[a]*PIN[b]-O[b]*PIN[a]);
  value[a]+=v;value[b]+=v;
 }
 for(int i=0;i<N;i++){
  int a=p[i];if(incident.base[a]>value[a])abort();
  for(int b=0;b<N;b++){
   if(b!=a&&!canBeAdj(a,b))continue;
   ll x=incident.solve(a,b);
   if(N<=12){
    ll optimum=incident.impossible;
    for(int mask=0;mask<(1<<N);mask++)
     optimum=min(optimum,incident.solve(a,b,mask));
    if(x!=optimum)abort();
    ++brute;
   }
   if(i+1<N&&b==p[i+1]){
    if(x>value[a]+value[b])abort();++arcs;
   }
   if(x==incident.impossible||a==b)continue;
   ++relax;
   if(x<incident.base[a]+incident.base[b])abort();
   if((x-incident.base[a]-incident.base[b])*INV_B+1e-11<tax[a][b])abort();
  }
 }
 printf("%d %d %d\n",brute,relax,arcs);return 0;
}
""",'checkPair()')
def randomcase(seed):
 r=random.Random(seed);n=5+seed%8;perm=r.sample(range(1,n+1),n)
 p=r.random()*.5
 edges=[(a,b)for i,a in enumerate(perm)for b in perm[i+1:]if r.random()<p]
 data=[str(n)+' 204 10000000000000']
 data+=['12 %d %d 5'%(r.randint(0,11000),r.randint(0,13000)) for _ in range(n)]
 data+=[' '.join('0.3' for i in range(n))]*(2*n)
 data+=[str(len(edges))]+['%d %d'%t for t in edges]
 for i in range(1,n+1):
  k=perm.index(i)+1
  data+=['%d %d'%(r.randint(1,k),r.randint(k,n))]
 data+=[' '.join(map(str,perm))]
 return ('\n'.join(data)+'\n').encode()
def proof():
 n='lkinvoicecheck';write(n,checker());cc(n)
 def case(a):
  q=sp.run([g/n],input=a,stdout=sp.PIPE,stderr=sp.PIPE)
  q.check_returncode()
  return list(map(int,q.stdout.split()))
 jobs=[randomcase(i)for i in range(112)]
 jobs+=[r['src'].read_bytes()+b'\n'+(g/'lkpair_17'/(r['id']+'_pathlk34.out')).read_bytes()+b'\n' for r in profiles('balance17',0)]
 with ThreadPoolExecutor(5)as pool:results=list(pool.map(case,jobs))
 print('bound validated',len(results),*[sum(t)for t in zip(*results)])
def compareModel():
 z=rank_code().replace('static int learnRank(){',source('adjacency')+'static int learnRank(){')
 z=z.replace('static constexpr int models=7;', 'static constexpr int models=16;')
 z=z.replace(' toll=.15;slotPrices();', ''' toll=.15;slotPrices();incident.init();
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(canBeAdj(u,v)){
  incident.extra[u][v]=float(min(1.,incident.joint(u,v)));
 }
''')
 z=z.replace('    label[z]=v==y;', '''    double gap=clamp((incident.extra[u][v]-tax[u][v])/r.unit,0.,4.);
    for(int j=0;j<3;j++){
     double rate=j==0?.09:j==1?.35:1.;
     row[7+j]=row[1]-rate*gap;row[10+j]=row[2]-rate*gap;row[13+j]=row[5]-4*rate*gap;
    }
    label[z]=v==y;''')
 return z
def assess():
 n='lkinvoice';write(n,compareModel());cc(n)
 process(n,'invoice',2,(k/'coefs.txt').read_text())
 raw=[list(map(int,r.split()[1:]))for r in (k/'invoice.txt').read_text().splitlines()]
 seq=[sum(y)for y in zip(*(v[1:]for v in raw))]
 for i in [1,7,8,9,2,10,11,12,5,13,14,15]:print('coverage',i,seq[0],*['%.2f'%(100*seq[p+i*4]/seq[0])for p in range(1,5)])
def develop(parent=None):
 z=parent or base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void edgePrices(',source('adjacency')+'static void edgePrices(')
 sub('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','''toll=.15;slotPrices();
 incident.mode=atoi(envs("STUDY","0"));
 incident.price(1./QG_EST);
 edgePrices(1.0/QG_EST);''')
 sub('swap(weight[i][j],weight[j][i]);','swap(incident.extra[i][j],incident.extra[j][i]);swap(weight[i][j],weight[j][i]);')
 sub('return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;', '''return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002+((incident.mode&512)?.12*min(unit,1.*incident.extra[u][v]):0.);''')
 sub('  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(incident.mode&1024)value-=.8*min(3.,r*incident.extra[u][v]);
  int k=count++;
  while(k&&key[k-1]<value)''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"bill %ld %d %d %.7f\n",iters,incident.computed,incident.miss,incident.time);
 purse.reset();closeWindows();''')
 return z
def pilot():
 n='lkbill';write(n,develop());cc(n)
 modes=[0,1,2,4,16,32,128,256,512,576,1024,1088,1536]
 tag='lkbill_a'
 test(tag,'balance14',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk42','pathlk44'],3.6,397711)
 report([tag])
if __name__=='__main__':proof();assess()

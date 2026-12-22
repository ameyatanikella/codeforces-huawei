from common import *
def labels():
 vals=[[float(t)for t in line.split()]for line in (k/'forkmodels.txt').read_text().splitlines()]
 assert len(vals)==5 and all(len(v)==44 for v in vals)
 return vals
def compare():
 z=base()
 raw=source('twins').split('struct ForkProbe')[0]
 raw=raw.replace('  if(i!=44)abort();','')
 b='static bool retried;'
 settings=','.join('{'+','.join(str(x)for x in line)+'}'for line in labels())
 z=z.replace(b,raw+'''struct Tutor{
 int mode=0;
 long votes=0,swaps=0,cachehits=0,calls=0,won=0;
 bool seen(const State&s,const Move&m,double cash)const{
  unsigned key=memo.mark(s,m);
  const auto&c=memo.saved[key>>16];
  return c.when&&c.key==key&&tide.at-c.when<4800&&cash<=c.room+.024*scal;
 }
 double score(const Prediction&p,int method)const{
  static const float matrix[5][44]={'''+settings+'''};
  float total=0;
  for(int j=0;j<44;j++)total+=p.f[j]*matrix[method][j];
  return total;
 }
} tutor;
'''+b)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 sub(' if(depth==prevDepth)retried=false;',' if(depth==prevDepth)retried=false,++tutor.calls;')
 sub('    // Pass the uncredited score down.', '''    if(depth&&(tutor.mode&1)&&tutor.seen(s,h,val)){
     ++tutor.cachehits;continue;
    }
    // Pass the uncredited score down.''')
 a='  if(more.b){\n   Reply::Trial'
 sub(a,'''  if(more.b&&backup.b&&branch&&tutor.mode>1){
   int q=tutor.mode/2-1;
   bool choose=false;
   ++tutor.votes;
   if(!q)choose=tutor.seen(s,more,remain)&&!tutor.seen(s,backup,credit);
   else{
    Prediction x,y;
    x.describe(s,w,more,g,room,remain,best,price,pressure,depth);
    y.describe(s,w,backup,g,room,credit,second,price,pressure,depth);
    double d=tutor.score(y,(q-1)%5)-tutor.score(x,(q-1)%5);
    choose=d>(q>5?.62:0.);
   }
   if(choose){
    ++tutor.swaps;swap(more,backup);swap(remain,credit);
    arg1=s.p[more.a];arg2=s.p[more.c];
   }
  }
'''+a)
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  tutor.mode=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++tutor.won;''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"tutor %ld %ld %ld %ld %ld %ld\n",iters,tutor.calls,tutor.won,tutor.votes,tutor.swaps,tutor.cachehits);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 n='lktutor';write(n,compare());cc(n)
 modes=[0,1,2,4,6,8,10,12,13,9,16,22]
 tag='lktutor_a'
 trial(tag,'balance5',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk17','pathlk15'],2.78,31082)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a/1e3,2)for a in map(st.mean,zip(*vals))])
 report([tag])

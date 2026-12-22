from common import *
def form(parent=None):
 z=parent or base()
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;',source('split')+'static bool retried;')
 sub('static int tails[24][3],heads[24][3];','static int tails[24][5],heads[24][5],openedN[24];')
 sub(' if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth){
  retried=false;
  splitPair.allow=(splitPair.mode&128)?3:1;
 }''')
 sub(' if(cell.when&&cell.key==index', ' if(!m.type&&cell.when&&cell.key==index')
 sub(' int v=w.delta(s,m,old,no);\n if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;\n int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};', ''' int v=0;
 int cuts[5]={m.a,m.a+m.c+1-m.b,m.c+1};
 openedN[depth]=3;
 if(m.type==5){
  auto &q=splitPair.choice[depth];
  v=q.pay;
  splitPair.put(s,w,depth,false);
  openedN[depth]=5;
  cuts[0]=q.x;cuts[1]=q.x+q.g-q.l;
  cuts[2]=q.y;cuts[3]=q.y+q.k-q.g;
  cuts[4]=q.l+(q.j<q.l)*(q.g-q.l)+(q.i<q.l)*(q.k-q.g);
 }else{
  v=w.delta(s,m,old,no);if(v==w.forbidden)return false;
  turn(s,w,m,v);
 }
 room-=v*pressure;''')
 sub(' for(int t=0;t<3;t++){\n  int k=cuts[t];',' for(int t=0;t<openedN[depth];t++){\n  int k=cuts[t];')
 sub('for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){','for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<openedN[k];j++){')
 sub('if(L==m.a&&D-1==m.c&&C==cuts[1])continue;','if(!m.type&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 sub('  if(more.b){\n   Reply::Trial', '''  auto split=[&](){
   auto &sp=splitPair;
   if(!sp.mode||!depth||!sp.allow||((sp.mode&32)&&depth!=prevDepth))return false;
   if((sp.mode&256)&&sp.frac<.49)return false;
   if((sp.mode&1024)&&sp.frac>.71)return false;
   if(!sp.choose(s,w,g,depth-1,room,price,pressure))return false;
   --sp.allow;++sp.picked;
   auto&q=sp.choice[depth-1];
   if(q.score>0){
    ++sp.direct;
    sp.put(s,w,depth-1,false);return true;
   }
   if(chainStep(s,w,q.m,q.room,price,pressure,depth-1)){
    ++sp.further;return true;
   }
   return false;
  };
  if((splitPair.mode&64)&&split())return true;
  if(more.b){
   Reply::Trial''')
 sub('  }\n }\n Move inv;inv.a=m.a;', '''  }
  if(!(splitPair.mode&64)&&split())return true;
 }
 if(m.type==5){splitPair.put(s,w,depth,true);return false;}
 Move inv;inv.a=m.a;''')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  splitPair.mode=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;splitPair.frac=frac;')
 sub('purse.reset();closeWindows();',r'''auto&d=splitPair;
 fprintf(stderr,"split %ld %ld %ld %ld %ld %ld %ld\n",iters,d.tried,d.legal,d.picked,d.direct,d.further,d.checked);
 purse.reset();closeWindows();''')
 return z
def tally(tag,n,modes):
 total=0
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  total+=sum(t[6]for t in vals)
  print(i,*[round(a/1000,2)for a in map(st.mean,zip(*vals))])
 print('full checks',int(total))
def verify():
 n='lksplit';write(n,form());cc(n)
 modes=[65536+i for i in (1,10,68,202,650)]
 tag='lksplitproof'
 trial(tag,'balance4',1,[n+':'+str(i)for i in modes],.62,755532,include={1,2,5,7,9,11,13,16,18,20,21,23,25})
 tally(tag,n,modes)
def pilot():
 from balanced_clock import test
 n='lksplit';assert write(n,form()).exists()
 modes=[0,1,2,4,8,10,16,32,64,65,66,68,74,128,138,256,512,522,578,1024]
 # 64 and 65 have identical logic; use their disagreement as a check.
 tag='lksplit_a'
 test(tag,'balance12',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk23','pathlk26'],3.57,851700)
 tally(tag,n,modes);report([tag])
if __name__=='__main__':verify();pilot()

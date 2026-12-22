from common import *
def rev(parent=None):
 z=parent or base()
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;',source('double')+'static bool retried;')
 sub('static int tails[24][3],heads[24][3];','static int tails[24][4],heads[24][4];')
 sub(' if(w.freeAll){applyMove(s,m);return;}',''' if(w.freeAll){applyMove(s,m);return;}
 if(m.type==2){applyMove(s,m);w.update(s,m,diff);return;}''')
 sub(' unsigned index=memo.mark(s,m);',''' unsigned index=memo.mark(s,m);
 if(m.type==2)index^=(s.p[m.j-1]*509+s.p[m.j]+1)*0x6728bc4du;
 int snapshot[505];int beforeTotal=w.total;
 if((bridge.plan&65536)&&m.type)copy_n(s.p.data(),N,snapshot);''')
 sub(' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,-1};
 if(m.type==2){
  ++bridge.opened;
  if(bridge.plan&65536)bridge.test(s,w);
  cuts[1]=m.a+m.c+1-m.j;
  cuts[2]=m.c+1-m.b+m.a;
  cuts[3]=m.c+1;
 }''')
 sub(' for(int t=0;t<3;t++){\n  int k=cuts[t];',' for(int t=0;t<4;t++){\n  int k=cuts[t];')
 sub('for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){','for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<4;j++){')
 sub('if(L==m.a&&D-1==m.c&&C==cuts[1])continue;','if(!m.type&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 sub('  if(more.b){\n   Reply::Trial',source('innerfour')+'  if(more.b){\n   Reply::Trial')
 for k in ['more','backup']:
  sub('Reply::Trial way=reply.record(s,'+k+',g);','Reply::Trial way{};if(!'+k+'.type)way=reply.record(s,'+k+',g);')
  arg='remain' if k=='more' else 'credit'
  sub('if(chainStep(s,w,'+k+','+arg+',price,pressure,depth-1)){reply.write(way);','if(chainStep(s,w,'+k+','+arg+',price,pressure,depth-1)){if(!'+k+'.type)reply.write(way);')
 sub(' turn(s,w,inv,-v);cell=', ''' if(m.type==2)inv.type=2,inv.j=cuts[2];
 turn(s,w,inv,-v);
 if((bridge.plan&65536)&&m.type){
  bridge.test(s,w);
  if(!equal(snapshot,snapshot+N,s.p.data())||w.total!=beforeTotal)abort();
 }
 cell=''')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  bridge.plan=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('   d+=relief.add(s,m);','''   d+=relief.add(s,m);
   if(m.type==2&&(bridge.plan&2))d+=bridge.credit(s,m);''')
 sub('    if(m.type||fraction<pivot)return;', '''    if(fraction<pivot)return;
    if(m.type){
     if(m.type!=2||!(bridge.plan&1))return;
     if((bridge.plan&128)&&fraction<.36)return;
     if((bridge.plan&256)&&fraction>.78)return;
     if(d+coin+1.92*scal<=bump)return;
     double worst=0,extra=bridge.credit(s,m,&worst);
     double value=d+((bridge.plan&2)?0.:extra);
     if(value+coin*(lose+fraction*fraction*ramp)+((bridge.plan&64)?.42:.82)*worst<=bump)return;
     if(!fourPrec(s,m))return;
     ++bridge.offered;
     prevDepth=fraction>=origin?layers:0;
     if(chainStep(s,win,m,value+coin,price,pressure,prevDepth)){
      ++bridge.won;tide.record(s);++accepted;if(!win.total)offerBest(s);
     }
     return;
    }''')
 sub('    if(!m.type&&fraction>=pivot){\n     int z0=', '''    if(m.type==2&&fraction>=pivot&&diff!=WindowPenalty::forbidden)rescue(pressure*diff);
    if(!m.type&&fraction>=pivot){
     int z0=''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"double %ld %ld %ld %ld %ld %ld %ld %ld\n",iters,bridge.offered,bridge.won,bridge.inner,bridge.used,bridge.passed,bridge.check,bridge.opened);
 purse.reset();closeWindows();''')
 return z
def display(tag,n,modes):
 total=0
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  total+=sum(t[6]for t in vals)
  print(i,*[round(a/1000,2)for a in map(st.mean,zip(*vals))])
 print('full cross checks',int(total))
def verify():
 n='lkdouble';write(n,rev());cc(n)
 modes=[65536+i for i in (3,12,15,527,1039)]
 tag='lkdoubleproof'
 trial(tag,'balance4',0,[n+':'+str(i)for i in modes],.5,629428,include={1,2,5,8,11,13,15,16,19,21,23,25})
 display(tag,n,modes)
def pilot():
 n='lkdouble';assert write(n,rev()).exists()
 modes=[0,1,2,3,4,5,7,8+4,15,20,36,39,65,67,129,131,257,259,516,1028,1039]
 tag='lkdouble_a'
 trial(tag,'balance10',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk23','pathlk26','pathlk27','pathlk28'],3.05,621292)
 display(tag,n,modes);report([tag])
if __name__=='__main__':
 # Publish and check the extended-chain controls before the joint panel.
 from extensions import test
 from calibrate23 import calibrate_source
 calibrate_source("23")
 test([],11,3.33)
 verify();pilot()

from goshawk import *
def account(z):
 expr='''struct Account{
 using Clock=chrono::steady_clock;
 ll row[4][36]={};
 ll *cur=row[0];bool sample;
 struct Timer{
  ll*where;Clock::time_point t;
  Timer(ll*x):where(x){if(where)t=Clock::now();}
  ~Timer(){if(where)*where+=chrono::duration_cast<chrono::nanoseconds>(Clock::now()-t).count();}
 };
 void phase(double f){cur=row[min(3,int(f*4))];}
 void show(){
  for(int i=0;i<4;i++){
   fprintf(stderr,"acct%d",i);
   for(ll v:row[i])fprintf(stderr," %lld",v);
   fputc('\\n',stderr);
  }
 }
} account;
'''
 i=z.index('static inline void turn');z=z[:i]+expr+z[i:]
 a=z.index('static bool chainStep(')
 e=z.index('// Track connections',a)
 c=z[a:e]
 c=c.replace(' if(depth==prevDepth)retried=false;', ''' auto *time=account.cur;
 int level=prevDepth-depth;
 if(!level)account.sample=(++time[1]%8==1);
 bool take=account.sample;
 Account::Timer chain(!level?time+2:nullptr);
 ++time[3];time[4]+=m.c+1-m.a;
 if(!level)retried=false;''')
 c=c.replace(' int v=w.delta(s,m,old,no);',' int v;{Account::Timer measure(take?time+5:nullptr);v=w.delta(s,m,old,no);}')
 c=c.replace(' turn(s,w,m,v);room-=v*pressure;', ''' {Account::Timer measure(take?time+6:nullptr);turn(s,w,m,v);}room-=v*pressure;++time[7];''')
 c=c.replace(' if(g>0){', ''' if(g>0){
  auto okay=[&](const Move&h){++time[14];Account::Timer measure(take?time+15:nullptr);return precedenceBlock(s,h);};''')
 c=c.replace('int tc=chronicle.moves(s,g,options,scene);','int tc;{Account::Timer measure(take?time+8:nullptr);tc=chronicle.moves(s,g,options,scene);}time[9]+=tc;')
 c=c.replace('    int xk=k?', '    ++time[10];int xk=k?')
 c=c.replace('   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});','''   ++time[11];int p;
   {Account::Timer measure(take?time+12:nullptr);p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});}''')
 c=c.replace('   double val=room+deltaF','   ++time[13];double val=room+deltaF')
 c=c.replace('!precedenceBlock(s,h)','!okay(h)')
 c=c.replace('    turn(s,w,h,p);return true;', '''    ++time[16];time[17]+=level;time[18]+=(level>=2);time[19]+=(level>=4);time[20]+=(level>=7);time[21]+=(t<0);
    {Account::Timer measure(take?time+22:nullptr);turn(s,w,h,p);}return true;''')
 c=c.replace('   if(backup.b&&!retried){','   if(backup.b&&!retried){++time[23];')
 c=c.replace(' turn(s,w,inv,-v);return false;',' ++time[24];time[25]+=m.c+1-m.a;{Account::Timer measure(take?time+26:nullptr);turn(s,w,inv,-v);}return false;')
 z=z[:a]+c+z[e:]
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;account.phase(frac);')
 z=z.replace('  extension=recovery/invT;', '  ++account.cur[0];extension=recovery/invT;')
 z=z.replace('   auto rescue=[&](double bump){','   auto rescue=[&](double bump){++account.cur[27];Account::Timer time((account.cur[27]&15)==0?account.cur+28:nullptr);')
 z=z.replace('   if(!m.type){turn(s,win,m,diff);}', '   if(!m.type){++account.cur[29];Account::Timer time(account.cur+30);turn(s,win,m,diff);}')
 z=z.replace(' purse.reset();closeWindows();',' account.show();purse.reset();closeWindows();')
 assert 'account.show' in z and '++time[10]' in z and '++time[16]' in z and 'time+26' in z
 return z
if __name__=='__main__':(b/'account.cpp').write_text(account(goshawk()))

from thin import *
def debt(z=None):
 z=z or lean()
 z=one(z,'static bool chainStep(',inc('debt')+'\nstatic bool chainStep(')
 z=one(z,'double price,double pressure,int depth){','double price,double pressure,int depth,Debt debt){')
 z=one(z,' if(g>0){\n  int u=s.p[g-1]', ''' if(debt.open()&&(debtMode&4))g=debt.border(s,g);
 if(g>0){
  int u=s.p[g-1]''')
 z=one(z,'  Move more,backup;int arg1=N,arg2=N;', '  Debt child,other;Move more,backup;int arg1=N,arg2=N;')
 z=one(z,'  tc=reply.entries(s,g,options,tc);', '''  tc=reply.entries(s,g,options,tc);
  if(debt.open())tc=debt.repair(s,g,options,tc);''')
 z=one(z,'   if(gain>0){\n    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;', '''   Debt after;
   if(!debt.next(s,h,after,depth&&(debtMode&2)))continue;
   if(!depth&&after.open())continue;
   if(gain>0&&!after.open()){
    if(tide.avoid(s,h,gain))continue;''')
 z=one(z,'    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;', '''    if(after.open())gain-=debtFee*scal;
    if(gain<=(branch?second:best))continue;''')
 z=one(z,'     if(branch)backup=more,second=best,credit=remain;', '     if(branch){backup=more;second=best;credit=remain;other=child;}child=after;')
 z=one(z,'     backup=h;second=gain;credit=val;','     backup=h;second=gain;credit=val;other=after;')
 z=z.replace('more,remain,price,pressure,depth-1)', 'more,remain,price,pressure,depth-1,child)').replace('backup,credit,price,pressure,depth-1)', 'backup,credit,price,pressure,depth-1,other)')
 z=one(z,'    if(filter0.select(s,m,', '    Debt first;\n    if(filter0.select(s,m,')
 z=one(z,'paid,win,pressure)&&precedenceBlock(s,m)){' if 'paid,win,pressure)&&precedenceBlock(s,m)){'in z else 'bump,win,pressure)&&precedenceBlock(s,m)){','bump,win,pressure)&&Debt{}.next(s,m,first,(debtMode&1)&&fraction>=origin)){')
 z=one(z,'price,pressure,prevDepth))','price,pressure,prevDepth,first))')
 z=one(z,' nextK=30;stepK=5;', ''' debtMode=atoi(envs("MODE","0"));debtFee=atof(envs("FEE",".15"));nextK=30;stepK=5;''')
 z=one(z,'      tide.record(s);++accepted;if(!win.total)offerBest(s);', '''      if((debtMode&8)&&!win.total&&!validOrder(s.p))abort();
      tide.record(s);++accepted;if(!win.total)offerBest(s);''')
 return z
if __name__=='__main__':build('debt',trial(debt()))

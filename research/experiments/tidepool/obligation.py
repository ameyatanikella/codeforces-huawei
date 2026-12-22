from build import *
sp=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
def screen(s,mode):
 a=s.index('   if(d+coin+pressure*old<=0){rescue(0);continue;}')
 b=s.index('   if(!(m.type==2?fourPrec',a)
 text='''   auto charge=[&](){
    if(m.type||fraction<pivot)return;
    int z0=s.p[m.a],z1=s.p[m.b];
    int pay=win.freeAll?0:win.weight[m.a]*win.distance(z0,m.a+m.c+1-m.b)
                          +win.weight[m.b]*win.distance(z1,m.a);
    rescue(pressure*(pay-old));
   };
   if(d+coin+pressure*old<=0){charge();continue;}
   auto reject=[&](int x){return d+coin<=pressure*x;};
   int diff=win.delta(s,m,old,reject);
   if(diff==WindowPenalty::forbidden||reject(diff)){
    charge();continue;
   }
'''
 if mode=='partial':
  text=text.replace('<=0){charge();continue;}','<=0){if(old)charge();else rescue(0);continue;}')
 if mode=='full':
  text='''   if(d+coin+pressure*old<=0){rescue(0);continue;}
   int diff=win.delta(s,m,old,[](int){return false;});
   if(diff==WindowPenalty::forbidden)continue;
   if(d+coin<=pressure*diff){rescue(pressure*diff);continue;}
'''
 return s[:a]+text+s[b:]
# The new endpoint estimate used by Eddy is also a lower bound for a
# rejected rotation before we have scanned the window interior.
save('wharf',screen(sp,'partial'))
save('pontoon',screen(sp,'both'))
save('bollard',screen(sp,'full'))

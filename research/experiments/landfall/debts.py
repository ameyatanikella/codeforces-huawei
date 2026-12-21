from build import *
# Split cases in which a penalty on an unchanged interior was counted as
# available credit from cases where this rotation can genuinely pay it off.
# In the former case let the chain use the same opportunity as a clean span.
s=replace(base,'   if(diff==WindowPenalty::forbidden||reject(diff))continue;','''   if(diff==WindowPenalty::forbidden||reject(diff)){
    if(old&&d+coin<=0.)rescue(0.);
    continue;
   }''')
save('wake',s)
# Loss measured after charging the endpoint displacements, including the
# exact value of any existing violation they remove. Early checks only
# use nonnegative penalties of the new arrangement.
s=replace(base,'   if(diff==WindowPenalty::forbidden||reject(diff))continue;', '''   if(diff==WindowPenalty::forbidden||reject(diff)){
    if(!m.type&&fraction>=pivot){
     int z0=s.p[m.a],z1=s.p[m.b];
     int pay=win.freeAll?0:win.weight[m.a]*win.distance(z0,m.a+m.c+1-m.b)
                           +win.weight[m.b]*win.distance(z1,m.a);
     rescue(pressure*(pay-old));
    }
    continue;
   }''')
save('eddy',s)

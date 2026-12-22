from tutorrelease import *
from once import adjust
def marginal(mode):
 # Specialize the tested policy, keeping the dual pricing projections.
 z=base()
 old='''    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    gain+=min(ceiling,weightR*opt);'''
 patch='''    if(!depth)continue;
    // The partial score already includes relief on these joins. When
    // projecting a repair, credit only what removing the bad join can
    // still recover. This affects search order and never the true bill.
    double wa=weak(xi,yj),wb=weak(xj,yk),wc=weak(xk,yi);
    double opt=max({wa,wb,wc});
    double rebate=wa==opt?relief.rebate[xi][yj]:wb==opt?relief.rebate[xj][yk]:relief.rebate[xk][yi];
    if(!relief.strength)rebate=0;
    double add=weightR*opt-.82*rebate;
'''
 if mode==65:patch+='    add-=.19*clamp(double(h.dC)*price*INV_B,-scal,scal);\n'
 elif mode==16:patch+='    add=.99*(opt-rebate);\n'
 elif mode==129:patch+='    add-=.12*scal*min(1.,.02*(D-L));\n'
 else:assert mode==1
 patch+='    gain+=min(ceiling,add);'
 assert z.count(old)==1
 return z.replace(old,patch)
def options():
 return dict(zip(['pathlk23','pathlk24','pathlk25'],map(marginal,[65,16,129])))
if __name__=='__main__':
 x=options();publish(x,goal=66290);confirm(x,'lkcharge',(10,11))

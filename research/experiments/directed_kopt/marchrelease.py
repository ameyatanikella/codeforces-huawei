from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def deepMove(mode,parent=None):
 assert mode in (1,4,32,512)
 z=base()if parent is None else parent
 if mode!=512:z=extend(4,z)
 hint={1:'',4:'&&fraction<=.66',32:'&&d<pressure*diff',512:''}[mode]
 old='   if(!m.type){turn(s,win,m,diff);}'
 assert z.count(old)==1
 return z.replace(old,'''   if(!m.type){
    // Keep the accepted proposal as the fallback. Test if the weak
    // transition it installs can be repaired with no new allowance.
    bool done=false;
    if(fraction>=origin&&fraction<=.953'''+hint+'''){
     prevDepth=layers;
     done=chainStep(s,win,m,pressure*diff,price,pressure,prevDepth);
    }
    if(!done)turn(s,win,m,diff);
   }''')
def issueSix():
 x={'pathlk36':deepMove(32),'pathlk37':deepMove(4),'pathlk38':deepMove(512)}
 if not all((g/q).exists()for q in x):publish(x,goal=66290)
 for name,code in x.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 return list(x)
def run(roundn):
 tag='lkcascadehold_'+str(roundn)
 names=issueSix()
 test(tag,'balance'+str(roundn),0,names+['judge403035776','pathlk15','pathlk26','pathlk31','pathlk33','pathlk35'],3.6,112563+roundn)
 show_paired(names+['pathlk26','pathlk31','pathlk33','pathlk35'],[tag])
if __name__=='__main__':run(19)

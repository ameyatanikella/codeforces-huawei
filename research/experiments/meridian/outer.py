"""Independent evaluation of the workspace Apex R7 experimental engine."""
from cpu import *
from crossing import audit
from release5 import export
def r7(m=None):
 z=Path('research/sources/former_names/solver_apexr7.cpp').read_text()
 return section(z,'static int E_NET=', 'struct SixJ{', '''static constexpr int E_NET=0,E_NETCAP=0,E_PIV=0,E_SH=0,E_EP=0,E_DP=0,E_CUT=0,E_CSK=0,E_BESTK=0,E_REF=0;
static constexpr int E_MEMOB=16,E_NOREP=0,E_PREFR=0,F_ROUND=2;
static double _INV_SCAL=1.;
static constexpr double E_TEND=.055,E_T0=.38;
static int L_MODE,L_FIRST,L_T1,F_MODE;
static double E_FADE=.075;
static void load5(){
 int t=SETTING;
 L_MODE=t&3;L_FIRST=t&4;L_T1=t&8;F_MODE=t&16?1:t&32?32:0;
 E_FADE=t&64?.11:t&128?.058:.075;
}
'''.replace('SETTING','atoi(envs("TRIAL","0"))'if m is None else str(m)))
if __name__=='__main__':
 z=r7()
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if 'build'in sys.argv:many({'cpu_outer':cpu(z),'outerAud':a})
 else:print(len(z),len(a))

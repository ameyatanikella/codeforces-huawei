from pathlib import Path
import re,sys
d=Path(__file__).parent
tag,base,seed,skip=sys.argv[1:5]
s=Path('bin/altitude/'+base+'.cpp').read_text()
# Retain the reference constructors only for small orders and difficult
# budgets. Include the Sidney fallback if the earliest deadline seed does not fit.
s=s.replace('if(N>1&&(N<50||atoi(envs("SID","0"))))','if(N>1&&(N<50||!validOrder(edf)||fullCost(edf)>B))')
s=s.replace('if(N<50||atoi(envs("ORIG","0"))){','if(N<50||none_of(seeds.begin(),seeds.end(),[](const auto&t){return validOrder(t.second)&&fullCost(t.second)<=B;})){')
s=s.replace('atoi(envs("PATHS","10"))',seed).replace('atof(envs("START","0."))',skip).replace('atoi(envs("SCANS","5"))','5')
s=re.sub('^ fprintf\\(stderr,"seed .*?;\\n','',s,flags=re.M)
s=s.replace('int order[505],early[506],late[506],at[505],tmp[505];','int order[505],early[506],late[506],tmp[505];').replace('at[u]=i;\n   early','\n   early').replace('  fill_n(at,N,-1);','')
s=s.replace('static double launch='+skip+';', 'constexpr double launch='+skip+';')
s=s.replace('\n\n\n','\n\n')
assert 'fprintf(stderr,' not in s
file=Path('research/sources/former_names/solver_'+tag+'.cpp')
assert not file.exists();file.write_text(s)

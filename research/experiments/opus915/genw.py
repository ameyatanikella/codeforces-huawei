import sys,json,copy
from pathlib import Path
root=Path('/Users/ameya/Downloads/files');sys.path.insert(0,str(root/'research/tools'))
from cfbench.families import generate
if __name__=='__main__':
    tag,seed,sib,win,free=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),float(sys.argv[4]),float(sys.argv[5])
    m=json.loads((root/'research/tools/cfbench/profiles.json').read_text());P=[]
    for p in m['profiles']:
        if p['profile'] in (1,11,13,14,15,19,24):
            p=copy.deepcopy(p);p['params'].update(win=win,free=free);p['params'].pop('bands',None);P.append(p)
    m['profiles']=P;generate(m,seed,sib,root/('bin/cf_local/cases/'+tag),6)

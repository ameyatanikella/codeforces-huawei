from pathlib import Path
from itertools import product

def build(extra=False):
    arms=[]
    for active,sg,est in product(range(2),range(2),range(2)):
        name=f'sl{active}{sg}{est}'
        path=Path(name+'.py')
        path.write_text(f'exec(open("join11{active}.py").read())\nexec(open("slotguide.py").read())\nslotguide({sg},{est})\n')
        arms.append(name)
    for i,(near,second) in enumerate([(1,0),(0,1),(1,1)]):
        name='slb'+str(i)
        Path(name+'.py').write_text(f'exec(open("join110.py").read())\nexec(open("slotguide.py").read())\nslotguide(True,True,{near},{second})\n')
        arms.append(name)
    return arms

if __name__=='__main__':print(*build())

from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('struct WindowPenalty{','''static int capW,feeW;
static inline int charge(int d){return d+(d>0?feeW:0);}
struct WindowPenalty{''')
for a,b in [('weight[k]*distance(v,k)','weight[k]*charge(distance(v,k))'),('sum+=w*weight[j]','sum+=charge(w)*weight[j]'),('weight[a]*u+weight[c]*v','weight[a]*charge(u)+weight[c]*charge(v)'),('delta+=d*w.multiplier[x]','delta+=charge(d)*w.multiplier[x]'),('w.D[k]=b*max(0,max(l,h))','w.D[k]=b*charge(max(0,max(l,h)))'),('mx>8','mx>capW'),('max(u,v)>8','max(u,v)>capW'),('if(d>8)','if(d>capW)'),('h-1+side)>8','h-1+side)>capW'),('j-(i<=j))>8','j-(i<=j))>capW'),(']-8',']-capW'),(']+8',']+capW'),('pressure=scale*.075*.25*control','pressure=scale*.075*.25*control/(1+.75*feeW)'),(' double nextMerge=.625;', ''' capW=atoi(envs("CAP","32"));feeW=atoi(envs("FEE","4"));
 double nextMerge=.625;''')]:
 assert a in s,a
 s=s.replace(a,b)
Path('research/sources/former_names/solver_v78.cpp').write_text(s)

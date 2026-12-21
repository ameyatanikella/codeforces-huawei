from pathlib import Path
import sys,subprocess as sp,re,difflib,collections
def toks(p):
 s=sp.check_output(['g++-16','-std=c++23','-E','-P',str(p)]).decode()
 s=s[s.rfind('struct ',0,s.index('88172645463325252ULL')):]
 return re.findall(r'"(?:[^"\\]|\\.)*"|[A-Za-z_]\w*|\d+(?:\.\d+)?|\S',s)
a,b=map(toks,sys.argv[1:3])
def seq(v):return ['ID' if t[0].isalpha() or t[0]=='_' else t for t in v]
def slices(z,k=15):
 stream=seq(z)
 last=0;out=[];x=[]
 for i,w in enumerate(stream):
  if w in (';','{','}'):
   x.append(tuple(stream[last:i+1]));out.append(z[last:i+1]);last=i+1
 return x,out
x,p=slices(a);y,q=slices(b);marks=difflib.SequenceMatcher(None,x,y,autojunk=False)
tab=collections.defaultdict(collections.Counter)
for i,j,n in marks.get_matching_blocks():
 for l in range(n):
  for t,r in zip(p[i+l],q[j+l]):
   if t[0].isalpha()or t[0]=='_':tab[r][t]+=1
d={k:v.most_common(1)[0][0]for k,v in tab.items()}
print('coverage',len(d),len(a),len(b))
aa=[''.join(v) for v in p];bb=[''.join(d.get(t,t) for t in v) for v in q]
for op,i,u,j,v in difflib.SequenceMatcher(None,aa,bb,autojunk=False).get_opcodes():
 if op!='equal':print(i,u-i,v-j,''.join(aa[i:u])[:65],'>',''.join(bb[j:v])[:100])
if len(sys.argv)>3:Path(sys.argv[3]).write_text('\n'.join(' '.join(d.get(t,t) for t in a) for a in q))

"""Preserve v38's preprocessor dictionary and verify a compacted source token for token.
The optional edit list describes just the changed bytes of the published parent."""
from profile import base,b
from pathlib import Path
import re,difflib,sys,hashlib,json,collections
sys.path.insert(0,'research/experiments/v36')
from packseq import tokens,lex,represent,sep,cr
baseline=Path('versions/compact/v38_original.cpp').read_text()
assert hashlib.sha256(baseline.encode()).hexdigest()=='6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5'
prefix=baseline.index('#define ')
body=baseline.index('\n',baseline.rindex('#define '))+1
rules=[line.split(maxsplit=2)[1:]for line in baseline[prefix:body].splitlines()]
def readrules(rules):
 dictionary={}
 for key,value in rules:
  dictionary[key]=tuple(zt for q in tokens(value) for zt in dictionary.get(q,[q]))
 return dictionary
dictionary=readrules(rules)
old=base()
first=old.index('struct RNG')
def plain(t):return tokens(t[t.index('struct RNG'):])
def packed(p):
 ds={t:k for k,t in dictionary.items()}
 longest=max(map(len,ds))
 result=[];k=0
 while k<len(p):
  for n in range(min(len(p)-k,longest),0,-1):
   chunk=p[k:k+n]
   if chunk in ds:
    result.append(ds[chunk]);k+=n;break
  else:result.append(p[k]);k+=1
 return represent(result)
def patch(s):
 assert s[:first]==old[:first]
 # Each original token has a corresponding start and end in the packed stream.
 expanded=[];idx={}
 for m in lex.finditer(baseline,body):
  idx[len(expanded)]=m.start()
  expanded.extend(dictionary.get(m[0],[m[0]]))
 idx[len(expanded)]=len(baseline.rstrip())
 assert tuple(expanded)==plain(old)
 x=old[first:].splitlines(True);y=s[first:].splitlines(True)
 a=[0];c=[0]
 for row in x:a.append(a[-1]+len(tokens(row)))
 for row in y:c.append(c[-1]+len(tokens(row)))
 src=plain(s)
 assert a[-1]==len(expanded) and c[-1]==len(src)
 ops=[]
 for mode,u,v,f,g in difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes():
  if mode=='equal':continue
  i,j,k,h=a[u],a[v],c[f],c[g]
  while i<j and k<h and expanded[i]==src[k]:i+=1;k+=1
  while i<j and k<h and expanded[j-1]==src[h-1]:j-=1;h-=1
  if i==j and k==h:continue
  while i not in idx:i-=1;k-=1
  while j not in idx:j+=1;h+=1
  if ops and ops[-1][1]>=i:
   p0,q0,r0,t0=ops.pop()
   ops.append([p0,j,r0,h])
  else:ops.append([i,j,k,h])
 ops=[(idx[i],idx[j]-idx[i],' '+packed(src[k:h])+' ')for i,j,k,h in reversed(ops)]
 t=baseline.rstrip()
 for start,width,z in ops:t=t[:start]+z+t[start+width:]
 assert tuple(w for q in tokens(t[body:]) for w in dictionary.get(q,[q]))==src
 return t,ops
safe='BADN BEST INV_B PIN accepted activeP adjust allow44 alpha applyMove available base44 before bestSeedCost bestSeedF bestV bits candidate carry cells center44 chain chainStep cheapest closeWindows coalBwd coalFwd commit44 complete considerRoute cost costWeight coverBound current cutoff deadline delta deltaBlock deltaF diff distance dueOrder edgePrices edgeScale extension extra feasibleMove feasibleSamples forbidden frac fraction freeAll frontierSearch fullCost generation highP hold44 impossible incoming incumbent init interval invT iters keepG label last later layer left left44 liftR limits listSchedule lowP mainPass mask maxBlock multiplier nShift offset oldKey order origin outgoing part peak phase44 precedenceBlock precedenceSwap pred preferred prefix prepareIncoming prevDepth prior priority readInt rebuild recent reject remCount remain repairToward right rng room scale scheduleBy scoreF seeds selected shift side slack slope slotPrices smithRatio start stepK stopped succ tokens total type units validOrder value value44 weight weightR width44 win'.split()
def digest(s):
 h=0
 for x in s:h=(h*31+ord(x))&4294967295
 return [len(s),h,hashlib.sha256(s.encode()).hexdigest()]
def release(src,name,goal=64940,extra=()):
 t,ops=patch(src)
 counts=collections.Counter(tokens(t))
 names={k for k in safe+list(extra) if counts[k]>0 and len(k)>2}
 used=set(counts)
 pool=[x+y for x in 'XVWQUKHJPFGDBC' for y in 'abcdefghijklmnopqrstuvwxyz0123456789' if x+y not in used]
 m={}
 need=cr(t+'\n')-goal
 # The edit names are whole C++ identifiers and never part of literals.
 for key in sorted(names,key=lambda k:(-counts[k]*(len(k)-2),k)):
  if need<=0:break
  if len(re.findall(r'\b'+key+r'\b',t))!=counts[key]:continue
  m[key]=pool[len(m)]
  need-=counts[key]*(len(key)-2)
 pat=r'\b[A-Za-z_]\w*\b'
 change=lambda s:re.sub(pat,lambda q:m.get(q[0],q[0]),s)
 t=change(t)
 # Wrap long lines at the last brace below 3400, keeping all other bytes intact.
 k=t.rindex('#define ');idx=t.index('\n',k)+1
 assert t[:prefix]==baseline[:prefix]
 newrules=readrules([line.split(maxsplit=2)[1:] for line in t[prefix:idx].splitlines()])
 def verify(t):
  assert tuple(w for q in tokens(t[idx:])for w in newrules.get(q,[q]))==tuple(m.get(z,z)for z in plain(src))
 verify(t)
 cut=[];k=0
 while True:
  end=t.find('\n',k)
  if end<0:end=len(t)
  if end-k>3700:
   j=t.rindex('}',k,k+3400)+1;cut.append(j);t=t[:j]+'\n'+t[j:];k=j+1
  elif end==len(t):break
  else:k=end+1
 verify(t)
 data=[ops,m,cut,digest(t)]
 (b/(name+'.edits')).write_text(json.dumps(data,separators=(',',':'))+'\n')
 print(name,'rename',len(m),'edit bytes',len(json.dumps(data)),'file',digest(t),'CRLF',cr(t+'\n'))
 assert cr(t+'\n')<=65536
 (b/(name+'.cpp')).write_text(t+'\n')
 (b/(name+'_readable.cpp')).write_text(src)
 return t
if __name__=='__main__':
 from cycle import change
 release(change(base(),{}),'packedTest')

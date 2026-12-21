"""A reversible C++ token dictionary for the contest's single-file limit."""
from functools import lru_cache
from pathlib import Path
import sys,re,os
# Loading this function must not change which pack.py is seen by spawned workers.
from importlib.util import module_from_spec,spec_from_file_location
_shrink_spec=spec_from_file_location('v27_shrink',Path(__file__).resolve().parent.parent/'v27/shrink.py')
_shrink=module_from_spec(_shrink_spec)
_shrink_spec.loader.exec_module(_shrink)
compact=_shrink.compact
# Token types used by this solver. Leave all preprocessing before the solver alone.
lex=re.compile(r'''(?x)
 //[^\n]*|/\*.*?\*/| (?:(?:u8|u|U|L)?(?:"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'))[\w]*
 |[A-Za-z_]\w*|(?:\.[0-9]|[0-9])(?:[EePp][+-]|[A-Za-z_0-9.])*
 |<=>|<<=|>>=|\.\.\.|->\*|::|\.\*|->|\+\+|--|<<|>>|<=|>=|==|!=|\|\||&&|(?:[+*%/\-^&|])=|<:|:>|<%|%>|%:
 |\S''',re.S)
def tokens(t):
 return tuple(q for q in lex.findall(t)if not q.startswith(('//','/*')))
@lru_cache(None)
def sep(a,b):
 if not a or not b:return 0
 if a[-1]=='/'and b[0]in '*/'or a[-1]==b[0]=='.':return 1
 if a[-1]=='<' and b[0]==':':return 1
 return int(tokens(a+b)!=(a,b))
def represent(t,length=0):
 l=[''];j=0
 for b in t:
  if length and j>length:
   j=0;l.append('\n')
  elif sep(l[-1],b):
   l.append(' ');j+=1
  l.append(b);j+=len(b)
 return ''.join(l)
def cr(s):return len(s.encode())+s.count('\n')
def solve(s,goal=65060,span=14,per=32,verbose=False):
 i=s.index('struct RNG')
 pre=compact(s[:i])
 src=s[i:]
 assert not re.search(r'^\s*#',src,re.M)
 stream=tokens(src)
 original=stream
 ids=set(stream)
 # Stay away from common all-caps definitions in platform SDKs.
 names=[x+y for x in "ZYXVUWQJKHLTBCPGF"for y in "abcdefghijklmnopqrstuvwxyz0123456789"if x+y not in ids]
 assert tokens(represent(stream))==stream
 output=[];meaning={};total=cr(pre+represent(stream,3400)+'\n')
 def update():
  return pre+''.join(output)+represent(stream,3400)+'\n'
 if verbose:print('input',total)
 for round0 in range(50):
  if total<=goal or len(meaning)>=len(names):break
  count=len(stream)
  valid=set()
  ranked=[]
  left=[0]+[sep(a,b)for a,b in zip(stream,stream[1:])]+[0]
  unit=[0]
  for a,m in zip(stream,left):unit.append(unit[-1]+len(a)+m)
  for k in range(1,span+1):
   stats={}
   for i in range(count-k+1):
    if k>1 and i not in valid:continue
    key=stream[i:i+k]
    z=stats.get(key)
    if z is None:stats[key]=[i]
    else:z.append(i)
   valid=set()
   for p,positions in stats.items():
    q=len(positions)
    if q<2:continue
    valid.update(positions)
    i=positions[0]
    length=unit[i+k]-unit[i]-left[i]
    if (length-2)*q+2*q<=length+13:continue
    # Exact replacements below may exclude some overlapping occurrences.
    lo=p[0][0].isalnum() or p[0][0]=='_';hi=p[-1][-1].isalnum() or p[-1][-1]=='_'
    score=(length-2)*q-length-13
    if not lo:score-=sum(int(i>0 and sep(stream[i-1],'Zq'))-left[i]for i in positions)
    if not hi:score-=sum(int(i+k<count and sep('Zq',stream[i+k]))-left[i+k]for i in positions)
    if score>0:ranked.append((score,p,positions))
   if not valid:break
  if not ranked:break
  ranked.sort(key=lambda z:-z[0])
  blocked=bytearray(count)
  selected={};num=0
  for sc,p,positions in ranked:
   if num>=per or len(meaning)>=len(names)or total<=goal:break
   word=names[len(meaning)]
   use=[];k=len(p);end=0
   cost=0
   for i in positions:
    if i<end or any(blocked[i:i+k]):continue
    old=unit[i+k]-unit[i]+left[i+k]
    a=stream[i-1]if i else ''
    b=stream[i+k]if i+k<count else ''
    change=old-2-sep(a,word)-sep(word,b)
    if change<=0:continue
    cost+=change;use.append(i);end=i+k
   if len(use)<2:continue
   header='#define '+word+' '+represent(p)+'\n'
   gain=cost-cr(header)
   if gain<=0:continue
   total-=gain;num+=1
   meaning[word]=p;output.append(header)
   for i in use:
    blocked[i:i+k]=b'1'*k;selected[i]=(k,word)
  if not num:break
  result=[];i=0
  while i<count:
   q=selected.get(i)
   if q:i+=q[0];result.append(q[1])
   else:result.append(stream[i]);i+=1
  stream=tuple(result)
  size=cr(update())
  if verbose:print(round0+1,len(meaning),len(stream),size)
  total=size
 # No macro is input-dependent. Check every token after full expansion.
 def expand(p):
  for q in p:
   if q in meaning:yield from expand(meaning[q])
   else:yield q
 assert tuple(expand(tokens(represent(stream,3400))))==original
 for q in output:
  word,description=q[8:].split(' ',1)
  assert tokens(description)==meaning[word]
 final=update()
 print('bytes lines CRLF definitions',len(final.encode()),final.count('\n'),cr(final),len(meaning),flush=True)
 return final
if __name__=='__main__':
 src,dest=sys.argv[1:3]
 s=solve(Path(src).read_text(),int(os.getenv('GOAL',64950)),int(os.getenv('SPAN',14)),int(os.getenv('PER',32)),'VERBOSE'in os.environ)
 assert cr(s)<=65536
 Path(dest).write_text(s)

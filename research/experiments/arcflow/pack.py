import re, sys
lines=open(sys.argv[1]).read().splitlines()
out, buf = [], []
def strip_comment(l):
    # drop // comments outside string and char literals
    r, q = [], None
    i = 0
    while i < len(l):
        c = l[i]
        if q:
            r.append(c)
            if c == '\\': r.append(l[i + 1]); i += 2; continue
            if c == q: q = None
        elif c in '"\'':
            q = c; r.append(c)
        elif l.startswith('//', i):
            break
        else:
            r.append(c)
        i += 1
    return ''.join(r).strip()
for l in lines:
    s = strip_comment(l)
    if not s: continue
    if s.startswith('#') or 'extern "C"' in s:
        if buf: out.append(''.join(buf)); buf = []
        out.append(s)
    else:
        # keep a space only where two word characters would otherwise merge
        if buf and re.match(r'\w', s) and re.search(r'\w$', buf[-1]): buf.append(' ')
        buf.append(s)
if buf: out.append(''.join(buf))
text = '\n'.join(out) + '\n'
open(sys.argv[2], 'w').write(text)
n = len(text.encode()); print(f'{sys.argv[2]}: {n} bytes LF, {n + text.count(chr(10))} CRLF')
names='priorLink model centroid Transport infer round rounds length adjust outer bound edges mass bins prob unit fee constraint freq degree dest out row loc pen temp steps slope rate freq blend toll target propose slope guess forward reverse frontierSearch anneal depth status control factor late edge bill grant origin sentinel choose net value noise noise0 first uint_type upper lower deltaSwap update expiry rebuild select prefix curve cap shift pressure choose reward signal graph adv lift skipWs order solve maxRun key span prepared scale earliest seconds orientation bestSeedF rng_seed lowP highP critical contribution pivot range accepted scoreF repair pins charge init slot heat ready prefixCount bestVal share cover margin last edgeScale join side learn variable junction WindowPenalty State shortlist pressure deadline price best range offerBest precedenceBlock width fraction mainPass impossible cost Move invQG side validOrder recent preferred diff INV_B total scale start smithRatio weight prefix iters readInt applyMove forbidden feasibleSamples bestSeedCost deltaBlock multiplier chain delta coalFwd frac reject tokens considerRoute fullCost order carry accepted incumbent candidate repairToward coverBound type coalBwd feasibleMove BEST offset cells units pred precedenceSwap BADN'.split()
import string
names=[x for x in dict.fromkeys(names) if x not in ('reverse','first','round','select','forward','out','upper','lower','solve','last','choose')]
codes=[a+b for a in 'zZyYqQ' for b in string.ascii_letters if not re.search(r'\b'+a+b+r'\b',text)]
mapping=dict(zip(names,codes))
text=re.sub(r'"(?:\\.|[^"\\])*"|\b\w+\b',lambda m:mapping.get(m[0],m[0]),text)
open(sys.argv[2],'w').write(text)
print('packed CRLF',len(text.encode())+text.count(chr(10)))
# Replace frequent token sequences with short macros. Keep timing hooks intact.
import collections
head,body=text.split('struct RNG',1)
body='struct RNG'+body
assert '\n#' not in body
tok=re.compile(r'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|0[xX][0-9a-fA-F]+[uUlL]*|(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?[uUlLfF]*|\w+|<<=|>>=|->|::|\+\+|--|<<|>>|<=|>=|==|!=|\|\||&&|[+*/%&^|!-]=|\S''')
def join(a):
 result=[]
 prev=''
 for t in a:
  if prev and ((prev[-1].isalnum() or prev[-1]=='_') and (t[0].isalnum() or t[0]=='_') or prev[-1]+t[0] in ('++','--','/*','//','->','<<','>>','&&','||','==','!=','+=','-=','*=','/=','>=','<=','&=','|=','^=','::') or prev[-1]=='.' and (t[0].isdigit() or len(prev)>1 and (t[0].isalpha() or t[0]=='_')) or prev[-1].isdigit() and t[0]=='.'):result.append(' ')
  result.append(t);prev=t
 return ''.join(result)
a=tok.findall(body)
assert tok.findall(join(a))==a
used=set(a)
for c in (x+y for x in 'XVUWY' for y in string.ascii_letters+string.digits):
 if c in used:continue
 choices=collections.Counter(tuple(a[i:i+j]) for j in range(1,6) for i in range(len(a)-j+1))
 # Keep generated macros away from user identifiers and string contents.
 opts=[( (len(join(t))-2)*n-len(join(t))-14,t) for t,n in choices.items() if n>=7]
 g,t=max(opts)
 if g<6:break
 head+='#define '+c+' '+join(t)+'\n'
 b=[];i=0
 while i<len(a):
  if a[i]==t[0] and tuple(a[i:i+len(t)])==t:
   b.append(c);i+=len(t)
  else:b.append(a[i]);i+=1
 a=b
 if len(head)+len(join(a))+head.count('\n')<65200:break
text=head+join(a)+'\n'
print('final CRLF',len(text)+text.count('\n'))
open(sys.argv[2],'w').write(text)

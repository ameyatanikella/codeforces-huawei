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
names='junction WindowPenalty State shortlist pressure deadline price best range offerBest precedenceBlock width fraction mainPass impossible cost Move invQG side validOrder recent preferred diff INV_B total scale start smithRatio weight prefix iters readInt applyMove forbidden feasibleSamples bestSeedCost deltaBlock multiplier chain delta coalFwd frac reject tokens considerRoute fullCost order carry accepted incumbent candidate repairToward coverBound type coalBwd feasibleMove BEST offset cells units pred precedenceSwap BADN'.split()
import string
codes=[a+b for a in 'zZyY' for b in string.ascii_letters if not re.search(r'\b'+a+b+r'\b',text)]
mapping=dict(zip(names,codes))
text=re.sub(r'"(?:\\.|[^"\\])*"|\b\w+\b',lambda m:mapping.get(m[0],m[0]),text)
open(sys.argv[2],'w').write(text)
print('packed CRLF',len(text.encode())+text.count(chr(10)))

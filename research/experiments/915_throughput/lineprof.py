#!/usr/bin/env python3
"""lineprof.py SRC FILES.. : self time per source line from macOS `sample` call trees"""
import sys,re,collections
src=open(sys.argv[1]).read().split('\n');L=collections.Counter();F=collections.Counter();tot=0
for f in sys.argv[2:]:
    t=open(f).read();t=t[t.index('Call graph:'):];t=t[:t.index('Total number in stack')] if 'Total number in stack' in t else t
    st=[]
    def pop():
        global tot
        d,c,ch,fn,ln=st.pop();s=c-ch
        if s>0:L[ln]+=s;F[fn]+=s;tot+=s
    for x in t.split('\n')[1:]:
        m=re.match(r'^([ +!:|]*)(\d+) (.*)$',x)
        if not m:continue
        d=len(m[1]);c=int(m[2])
        while st and st[-1][0]>=d:pop()
        if st:st[-1][2]+=c
        fn=re.sub(r'\(.*','',m[3])[:40];q=re.search(r'\.cpp:(\d+)',m[3]);st.append([d,c,0,fn,int(q[1]) if q else m[3][:40]])
    while st:pop()
print('samples',tot);print(' '.join(f'{k.strip()}:{100*v/tot:.1f}%' for k,v in F.most_common(12)))
for k,v in L.most_common(55):print(f'{100*v/tot:5.1f}% {k}: {src[k-1].strip()[:150] if isinstance(k,int) else ""}')

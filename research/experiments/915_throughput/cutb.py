"""cutb.py FILE sig=>body ... : empty the bodies of functions a diagnostic does not need"""
import sys
p=sys.argv[1];s=open(p).read()
for a in sys.argv[2:]:
    sig,new=a.split('=>');assert s.count(sig)==1,(s.count(sig),sig);i=s.index(sig);k=s.index('{',i+len(sig)-1);q=0;e=k
    while True:
        q+=(s[e]=='{')-(s[e]=='}')
        if not q:break
        e+=1
    s=s[:k]+new+s[e+1:]
open(p,'w').write(s)

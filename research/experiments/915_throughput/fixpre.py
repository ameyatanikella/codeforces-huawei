import re
NAMES='VI VU VF VH VL VS VB VX gather4 gather2 lanes none ftz AI AL TICK OX'.split()
def fixpre(t,m):
    """apply the packer's renames to the vector helpers defined in the header block"""
    f=lambda z:re.sub(r'\b('+'|'.join(NAMES)+r')\b',lambda q:m.get(q[1],q[1]),z)
    if 'typedef int VI ' in t:
        i=t.index('typedef int VI ');j=t.index('#endif',t.index('bool none(VH'))+6;t=t[:i]+f(t[i:j])+t[j:]
    if '#define TICK ' in t:
        i=t.index('#if defined(__x86_64__)\n#define TICK');j=t.index('#endif',i)+6;t=t[:i]+f(t[i:j])+t[j:]
    return t

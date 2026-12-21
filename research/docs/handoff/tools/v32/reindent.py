import sys,re
out=[]
for line in open(sys.argv[1]).read().split('\n'):
    m=re.match(r'^( +)',line)
    if m:
        n=len(m[1]);line='\t'*(n//4)+' '*(n%4)+line[n:]
    out.append(line.rstrip())
open(sys.argv[2],'w').write('\n'.join(out))

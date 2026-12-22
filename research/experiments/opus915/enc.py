"""enc.py IN OUT : compact text instance (<256KB) for judge timing. gains/risks merged to 1 char each pair, risk derived from a hash."""
import sys
t=open(sys.argv[1]).read().split();n=int(t[0]);o=[' '.join(t[:3])];i=3
for k in range(n):o.append(' '.join(t[i+4*k:i+4*k+4]))
i+=4*n;g=[float(x) for x in t[i:i+n*n]];i+=2*n*n
m=int(t[i]);i+=1
rest=[str(m)]+[' '.join(t[i+2*k:i+2*k+2]) for k in range(m)];i+=2*m
rest+=[' '.join(t[i+2*k:i+2*k+2]) for k in range(n)]
s='\n'.join(o)+'\n'+''.join(chr(35+min(89,int(x*.9))) for x in g)+'\n'+'\n'.join(rest)+'\n'
open(sys.argv[2],'w').write(s);print(sys.argv[2],n,len(s),'max 262144')

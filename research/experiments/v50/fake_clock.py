# make a deterministic fake-clock test copy: fake.py SRC DST
import sys
s=open(sys.argv[1]).read()
key="#else\nstatic double elapsed(){\n"
assert s.count(key)==1, s.count(key)
s=s.replace(key,key+' {static long long c=0;static double st=atof(getenv("FAKE_STEP")?getenv("FAKE_STEP"):"4e-5");return (double)(++c)*st;}\n')
open(sys.argv[2],'w').write(s)

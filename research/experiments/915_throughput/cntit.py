import sys
src,out=sys.argv[1:3];s=open(src).read()
a=' for(;;iters++){\n';assert s.count(a)==1,s.count(a)
s=s.replace(a,' for(;;iters++){ITS++;\n')
i=s.index('struct State{') if s.count('struct State{') else 0
s=s[:i]+'static long ITS=0;static double ITF[4]={0,0,0,0};static long ITC[4]={0,0,0,0};\n'+s[i:]
i=s.rindex(' string buf;\n');s=s[:i]+' fprintf(stderr,"ITERS %ld\\n",ITS);\n'+s[i:]
open(out,'w').write(s)

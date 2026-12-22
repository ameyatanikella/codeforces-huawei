"""mkt.py SRC NAME : local test build g_NAME (instruction clock) from a full hybrid source"""
import sys,subprocess as sp
src,name=sys.argv[1:3];s=open(src).read();assert s.count('build(cur,TL*.5)')==1;s=s.replace('build(cur,TL*.5)','build(cur,TL*.36)');open('/private/tmp/claude-501/s/648241982013/scratchpad/_t.cpp','w').write(s)
r=sp.run(['python3','mkstat2.py','/private/tmp/claude-501/s/648241982013/scratchpad/_t.cpp','g_'+name+'.cpp'],capture_output=True,text=True)
if r.returncode:print(r.stderr[-800:]);sys.exit(1)
s=open('g_'+name+'.cpp').read();assert s.count('envd("BSTOP",.36)')==1;s=s.replace('envd("BSTOP",.36)','envd("BSTOP",.5)');open('g_'+name+'.cpp','w').write(s)
r=sp.run(['g++-16','-O2','-std=c++23','g_'+name+'.cpp','-o','g_'+name],capture_output=True,text=True);print('\n'.join(l for l in r.stderr.split('\n') if 'error' in l)[:1500] or 'ok '+name)

import sys
# mkw.py SRC OUT kmx sf warm : beam start on wide-window inputs too
src,out,kmx,sf,warm=sys.argv[1:6];s=open(src).read()
def R(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a);s=s.replace(a,b)
R('static double KMX=.3;\n','')
R('if(gd.K>(gd.pr.empty()?KMX+.2:KMX)*N)return false;',f'if(gd.K>(gd.pr.empty()?.5:.3)*N){{if(gd.K>{kmx}*N)return false;stop*={sf};warm={warm};}}')
open(out,'w').write(s)

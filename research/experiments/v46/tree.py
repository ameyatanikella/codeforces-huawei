from common import *
def tree(s):
 s=sub(s,' double nextMerge=.625;', ''' int parts46=atoi(envs("PARTS","16")),level46=0,depth46=atoi(envs("RANK46","4"));
 int block46=net.size/parts46;
 int mix46=atoi(envs("MIX46","0"));
 double nextMerge=net.start+(.975-net.start)/parts46;''')
 s=sub(s,'    nextMerge+=.085;', '''    nextMerge+=(.975-net.start)/parts46;
    ++level46;
    int span46=block46*min(depth46,level46&-level46);''')
 s=sub(s,'    State b=BEST;','    State b=mix46&&level46%mix46?s:BEST;')
 s=sub(s,'    net.solve(b,deadline,max(0,net.n-960));','    net.solve(b,deadline,max(0,net.n-span46));')
 s=sub(s,'    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));', '''    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05),max(0,net.n-net.size/atoi(envs("FINAL46","1"))));''')
 return s
if __name__=='__main__':write('tree',counts(tree(base())))

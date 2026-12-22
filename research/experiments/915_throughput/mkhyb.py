#!/usr/bin/env python3
"""mkhyb.py OUT [GUIDE.h BEAM.h DRIVER.txt] : fast3 with its constructive seeds, small-case searches and band search replaced by the priced path model and its beam"""
import re,sys
from pathlib import Path
d=Path('/Users/ameya/Downloads/files/research/experiments/915_throughput')
out=sys.argv[1];gh,bh,dr=(sys.argv[2:5]+['eax/guide5.h','eax/beam5.h','eax/driver.txt'][len(sys.argv)-2:])[:3]
s=(d/'fast3.cpp').read_text()
def rep(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b)
def drop(sig,to=''):
    global s
    assert s.count(sig)==1,(s.count(sig),sig);i=s.index(sig);k=s.index('{',i);q=0;p=k
    while True:
        if s[p]=='{':q+=1
        elif s[p]=='}':
            q-=1
            if not q:break
        p+=1
    p+=1
    while s[p] in ' ;\n':p+=1
    s=s[:i]+to+s[p:]
for f in ('struct Dinic{','static vector<int>smithWithin(','CW static vector<int>sidneyOrder(','CW static void jointSeeds(','static vector<int>assignment(','CW static vector<int>cycleCoverPath(',
          'CW static void mergeChains(','CW static void frontierSearch(','CW static void exactBudget(','CW static bool smallSearch(','CW static void exactWindowDP(','static void buildNetEdges('):drop(f)
i=s.index('struct Band{');i=s.rindex('\n',0,i)+1;drop('LX struct Band{' if 'LX struct Band{' in s else 'struct Band{')
# header: vector types and flush-to-zero
rep('typedef short VS __attribute__((vector_size(16)));\n','typedef short VS __attribute__((vector_size(16)));\ntypedef unsigned char VB __attribute__((vector_size(8)));\ntypedef int VX __attribute__((vector_size(32),aligned(4)));\n')
rep('AI bool none(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}\n','AI bool none(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}\nAI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}\n')
rep('AI bool none(VH x_){VL y_=(VL)x_;return !(y_[0]|y_[1]|y_[2]|y_[3]);}\n','AI bool none(VH x_){VL y_=(VL)x_;return !(y_[0]|y_[1]|y_[2]|y_[3]);}\nAI void ftz(){}\n')
def conv(t):
    t=re.sub(r'#ifndef LAP\n#define LAP\(i\)\n#endif\n','',t);t=re.sub(r' *LAP\(\d\)','',t);t=re.sub(r'//[^\n]*','',t)
    t=re.sub(r'FI Z sum8\(const Z\*s\)\{\n#ifdef.*?#endif\n\}\n','',t,flags=re.S);t=re.sub(r'FI void pick\(.*?#endif\n\}\n','',t,flags=re.S)
    t=re.sub(r' FI int sign8\(I8 c\)\{\n#ifdef.*?#endif\n \}\n','',t,flags=re.S);t=re.sub(r'#ifdef __AVX2__\n  __builtin_ia32_ldmxcsr[^\n]*\n#endif\n','  ftz();\n',t)
    t=re.sub(r'^#define FI.*$','',t,flags=re.M)
    assert '#' not in t,t[max(0,t.index('#')-200):t.index('#')+200]
    t=re.sub(r'^typedef .*$','',t,flags=re.M)
    t=re.sub(r'typedef int V8 [^;]*;','',t).replace('*(const V8*)s.b','*(const VX*)s.b');t=re.sub(r'typedef unsigned char B8 [^;]*;','',t);t=re.sub(r'\bB8\b','VB',t)
    t=re.sub(r'\bZ\b','VF',t);t=re.sub(r'\bI8\b','VI',t);t=re.sub(r'\bU\b','uint64_t',t);t=re.sub(r'\bFI\b','AI',t);t=re.sub(r'\bsign8\b','lanes',t);t=t.replace('pred_','pred').replace('QQ*.001','Qsum').replace('(double)','(double)')
    t=re.sub(r'\bextra\b','anchorCost',t);t=re.sub(r'\bBud\b','B',t);t=t.replace('__attribute__((always_inline))','AL')
    t=re.sub(r'template<int WN>void run','template<int WN>OX void run',t)
    t=t.replace('double g=0,e=0,t=L0,co=anchorCost;','double g=0,e=0,t=0,co=anchorCost;')
    if 'struct Beam' in t:assert 't=0,co=anchorCost' in t
    return t
g=conv((d/gh).read_text());b=conv((d/bh).read_text())
helpers='''AI VF sum8(const VF*s){
 VF a[4];for(int i=0;i<4;i++)a[i]=__builtin_shuffle(s[2*i],s[2*i+1],VI{0,8,1,9,4,12,5,13})+__builtin_shuffle(s[2*i],s[2*i+1],VI{2,10,3,11,6,14,7,15});
 for(int i=0;i<2;i++)a[i]=__builtin_shuffle(a[2*i],a[2*i+1],VI{0,1,8,9,4,5,12,13})+__builtin_shuffle(a[2*i],a[2*i+1],VI{2,3,10,11,6,7,14,15});
 return __builtin_shuffle(a[0],a[1],VI{0,1,2,3,8,9,10,11})+__builtin_shuffle(a[0],a[1],VI{4,5,6,7,12,13,14,15});
}
AI void pick(float*o,const float*t,const int*ix,int n){for(int i=0;i<n;i+=8)*(VF*)(o+i)=(VF)gather4(t,*(const VI*)(ix+i));}
'''
drv=(d/dr).read_text()
k=s.index('int main(){')
s=s[:k]+'HX\n'+helpers+g+'\n'+b+'\n'+drv.split('//MAIN')[0]+'\nLX\n'+s[k:]
s=s.replace('#define CW __attribute__((__optimize__("O1"),__noinline__))\n','#define CW __attribute__((__optimize__("O1"),__noinline__))\n#define OX __attribute__((__optimize__("O3")))\n',1).replace('#define LX\n#define CW\n','#define LX\n#define CW\n#define OX\n',1)
# main: the new start replaces the seeds and the repair phases
i=s.index(' vector<pair<string,vector<int>>>seeds;\n');j=s.index('  {\n   int mobility=0;');s=s[:i]+drv.split('//MAIN')[1]+s[j:]
i=s.index('    buildNetEdges();');j=s.index('   }\n  }\n  State s=BEST.p.empty()?cur:BEST;');s=s[:i]+s[j:]
rep('.91:.82;','.95:.95;');rep('net.solve(cur,min(TL*.945,tm+TL*0.05))','net.solve(cur,min(TL*.985,tm+TL*0.05))')
rep(' double start=elapsed(),invDur=1.0/max(1e-9,deadline-start);',' double start=elapsed();if(heat>.5)start-=WARM/(1-WARM)*(deadline-start);double invDur=1.0/max(1e-9,deadline-start);')
rep('static void anneal(State&s,RNG&rng,double deadline,','static double WARM=.5;\nstatic void anneal(State&s,RNG&rng,double deadline,')
(d/out).write_text(s);print(out,len(s))

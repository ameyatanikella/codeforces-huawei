import sys
s=open('j_base.cpp').read()
k='using namespace std;'
def mk(n,pre,f=lambda x:x):
    t=f(s); i=t.index(k); open(n,'w').write(t[:i]+pre+t[i:])
mk('f_avx2.cpp','#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")\n')
mk('f_fma.cpp','#pragma GCC target("avx2,fma,bmi,bmi2,popcnt,lzcnt")\n')
mk('f_sse4.cpp','#pragma GCC target("sse4.2,bmi,bmi2,popcnt,lzcnt")\n')
mk('f_sky.cpp','#pragma GCC target("arch=skylake")\n')
mk('f_o2.cpp','',lambda t:t.replace('GCC optimize(\\"O3\\")','GCC optimize(\\"O2\\")'))
mk('f_base2.cpp','// again\n')
mk('f_unroll.cpp','',lambda t:t.replace('GCC optimize(\\"O3\\")','GCC optimize(\\"O3,no-tree-vectorize\\")'))

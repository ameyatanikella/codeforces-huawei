from pathlib import Path
s=Path('versions/compact/v65_g17.cpp').read_text()
s='// Fixed-work performance probe only. Do not submit.\n'+s[s.index('#include'):]
s=s[:s.index('#if defined(_WIN32)')]+'''static unsigned steps;
static double elapsed(){return ++steps*(4.75/17000.0);}
''' + s[s.index('#define Xa'):]
s=s[:s.index('readAll();N=')]+'''unsigned seed=1;scanf("%u",&seed);RNG gen(seed+85347);
N=497;L0=2000;B=3800000000LL;Qv.resize(N);O.resize(N);PIN.resize(N);POUT.resize(N);Qsum=0;
for(int i=0;i<N;i++){Qsum+=Qv[i]=gen.zj(60)+1;O[i]=100+gen.zj(2000);PIN[i]=1+gen.zj(40);POUT[i]=1+gen.zj(50);}
SR.resize(N*N);for(auto &x:SR){x=gen.zj(100001);x|=gen.zj(1001)<<17;}
succ.resize(N);Zj.resize(N);lo.resize(N);hi.resize(N);
for(int i=0;i<N;i++){lo[i]=max(0,i-55-gen.zj(180));hi[i]=min(N-1,i+55+gen.zj(180));}
''' +s[s.index('U=Qsum+100.0*'):]
s=s.replace('closeWindows();zk(s);','closeWindows();printf("iterations %ld accepted %ld ",zF,zX);zk(s);')
s=s[:s.index('string buf;Xb k')]+'''unsigned h=0;for(int x:out)h=h*31+x;
printf("GCC %s bits %d checks %u hash %u ms %.1f\\n",__VERSION__,int(8*sizeof(void*)),steps,h,1000*chrono::duration<double>(chrono::steady_clock::now()-T_START).count());}
'''
Path('bin/cpp17/probe.cpp').write_text(s)
print('size',len(s)+s.count('\n'))

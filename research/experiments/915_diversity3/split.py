from build import *
s=(d/'nearest.cpp').read_text()
def fork(p,amt,mode):
 t=s.replace('double price=1.){\n  copy_n(s.p.data()', 'double price=1.,double toll=0){\n  copy_n(s.p.data()')
 t=t.replace('  auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;};','''  int link[506];link[N]=s.p[0];
  for(int i=0;i<N;i++)link[s.p[i]]=i+1<N?s.p[i+1]:N;
  auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002-(link[a]==b?toll:0);};''')
 t=t.replace('validOrder(ans)&&scoreF(ans)>s.F()+1e-12','validOrder(ans)&&scoreF(ans)>s.F()+1e-12-50*toll').replace('price==1.?1.5:2.5);','price==1.?1.5:2.5,toll);')
 t=t.replace('    net.solve(b,deadline,max(0,net.n-960));','''    bool fork=PERIOD;
    net.solve(b,deadline,max(0,net.n-960),1.,fork?AMOUNT:0.);
    if(fork&&b.F()<BEST_F-1e-12&&RESTART){
     s=b;win.total=0;win.init(s);
    }'''.replace('PERIOD',p).replace('AMOUNT',str(amt)).replace('RESTART',mode))
 assert 'double toll' in t and 'link[N]=s.p' in t
 return t
v={'split':fork('frac>.68&&frac<.75',.000018,'true'),'pivotdp':fork('frac<.85',.000008,'b.F()>s.F()-pressure*win.total'),'roam':fork('frac<.66||frac>.78&&frac<.82',.00004,'true'),'branchdp':fork('frac>.76&&frac<.85',.000012,'true')}
compile_cases(v,sys.argv[1:])

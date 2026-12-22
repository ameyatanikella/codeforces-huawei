from build import *
s=(d/'shuttle.cpp').read_text()
a='  if(i>l&&r.range(3))d=(d+1+r.range(C-1))%C;'
assert a in s
v={}
v['weft']=s.replace(' int d=0;\n for(int i=l;i<h;i++){',''' int d=0;
 int donor=recent.count?r.range(recent.count):0;
 for(int i=l;i<h;i++){''').replace(a,a+'''
  for(int b=0;b<C;b++)if(num[b]&&recent.count&&recent.next[job[b][num[b]]][donor]==s.p[i]){d=b;break;}''')
v['sortedcost']=s.replace(' int d=0;\n for(int i=l;i<h;i++){',''' int d=0;
 int pool[L];iota(pool,pool+L,0);
 sort(pool,pool+L,[&](int x,int y){return smithRatio(s.p[l+x])<smithRatio(s.p[l+y]);});
 for(int b=0;b<L;b++)color[s.p[l+pool[b]]]=b*C/L;
 for(int i=l;i<h;i++){''').replace(a,'  d=color[s.p[i]];')
v['tension']=s.replace(a,'''  double best=-1e30;
  for(int z=0;z<C;z++){
   int u=num[z]?job[z][num[z]]:-1,v=s.p[i];
   double score=(u>=0?sv(u,v)*s.invQG-.002*rv(u,v):0.)+scal*(.47*shock[r.next()&65535]-.12*num[z]);
   if(score>best)best=score,d=z;
  }''')
compile_cases(v,sys.argv[1:])

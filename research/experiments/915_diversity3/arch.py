from build import *
s=(d/'policy.cpp').read_text()
def arches(s,gate,cap):
 code=''' if(GATE){
  double L=-1e9,R=-1e9;
  auto q0=[&](int a,int b){
   int x=s.at(a),y=s.at(b);
   return sv(x,y)*s.invQG-.002*rv(x,y);
  };
  for(int k=1;k<=CAP;k++){
   if(b>=k){
    double f=q0(b-k-1,b)-q0(b-k-1,b-k)+scal*.025*coins[r.next()&4095];
    if(f>L)L=f,l=k;
   }
   if(c+k<=N){
    double f=q0(c-1,c+k)-q0(c+k-1,c+k)+scal*.025*coins[r.next()&4095];
    if(f>R)R=f,q=k;
   }
  }
 }
'''.replace('GATE',gate).replace('CAP',str(cap))
 return s.replace(' int a=b-l,d=c+q;',code+' int a=b-l,d=c+q;')
def memory(s):
 return s.replace(' int b=s.pos[u]+1,c=s.pos[v];',''' if(recent.count==16&&r.range(2)){
  int y=recent.next[u][r.range(16)];if(y>=0)v=y;
 }
 int b=s.pos[u]+1,c=s.pos[v];''')
v={'bridgecut':arches(s,'true',7),'meeting':arches(s,'r.range(2)',5),'tandem':arches(memory(s),'true',6),'recall':memory(s)}
for t in v.values():assert t!=s
compile_cases(v,sys.argv[1:])

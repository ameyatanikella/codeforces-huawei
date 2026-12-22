from pathlib import Path
import sys
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
code=r'''
// Undo a blocked rotation unless a second rotation can relocate the
// bottleneck. All newly inverted arcs must share the relocated endpoint.
static int gateMode=atoi(envs("MODE","1"));
static bool gate(State&s,WindowPenalty&w,const Move&m,int diff,double room,double price,double pressure,RNG&r){
 int a=m.a,b=m.b,c=m.c+1,x=-2,y=-2;
 if(c-a<3||min(c-b,b-a)>7)return false;
 int first=c,last=a;
 auto edge=[&](int i,int j){
  if(x==-2)x=i,y=j;
  if(x!=i)x=-1;
  if(y!=j)y=-1;
  first=min(first,j-b+a);last=max(last,i+c-b);
  return x>=0||y>=0;
 };
 if(b-a<c-b){
  for(int i=a;i<b;i++)for(int v:succ[s.p[i]]){
   int j=s.pos[v];if(j>=b&&j<c&&!edge(i,j))return false;
  }
 }else{
  for(int j=b;j<c;j++)for(int u:pred[s.p[j]]){
   int i=s.pos[u];if(i>=a&&i<b&&!edge(i,j))return false;
  }
 }
 if(x==-2)return false;
 turn(s,w,m,diff);
 Move best;int charge=0;double val=0,top=gateMode==1?0.:-extension;
 for(int side=0;side<=1;side++){
  if((side?y:x)<0)continue;
  int h=side?y-b+a:x+c-b;
  int len=gateMode==3?1+r.range(4):1;
  for(int l=1;l<=len;l++){
   int A=side?h:h-l+1,C=A+l;
   if(side?C>a+c-b:A<a+c-b)break;
   int v=s.p[h];
   int left=side?last+1:max(0,lo[v]-8-l+1),right=side?min(N,hi[v]+8+l):first;
   for(int k=left;k<=right;k++){
    Move z;z.a=side?A:k;z.b=side?C:A;z.c=(side?k:C)-1;
    if(z.a==a&&z.b==a+c-b&&z.c==c-1)continue;
    deltaBlock(s,z);
    double f=room+deltaF(s,z,1,price);
    if(f+pressure*w.before(z)<=top)continue;
    int d=w.delta(s,z,w.before(z),[&](int u){return f-pressure*u<=top;});
    if(d==w.forbidden||f-pressure*d<=top||!precedenceBlock(s,z))continue;
    best=z;val=f;charge=d;top=f-pressure*d;
   }
  }
 }
 if(best.b){
  if(top>0){turn(s,w,best,charge);return true;}
  prevDepth=layers;
  if(chainStep(s,w,best,val,price,pressure,layers))return true;
 }
 Move inv=m;inv.b=a+c-b;inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;
 turn(s,w,inv,-diff);return false;
}
'''
s=s.replace('// Track connections',code+'\n// Track connections')
s=s.replace('if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){','''if(!m.type&&((int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng))||
       (fraction>.16&&gate(s,win,m,diff,d+coin-pressure*diff,price,pressure,rng)))){''')
if len(sys.argv)>1:
 name=sys.argv[1];s=s.replace('static int gateMode=atoi(envs("MODE","1"));','static constexpr int gateMode='+sys.argv[2]+';')
else:name='gate'
Path('bin/crest914/'+name+'.cpp').write_text(s)

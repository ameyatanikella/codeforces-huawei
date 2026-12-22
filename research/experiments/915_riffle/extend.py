from build import *
s=(d/'bids.cpp').read_text()
def future(code):
 return s.replace('   if(n>=3)score+=.65*g(k,base);',code)
a='''   double ret=g(k,base);
   if(k){
    int u=s.p[k-1];
    for(int j=0;j<4&&j<PREFN[u];j++){
     int p=s.pos[PREF[24*u+j]&65535];
     if(abs(p-base)>reach||p==k)continue;
     ret=max(ret,g(k,p)-g(p,p)+.5*g(p,base));
    }
   }
   score+=.75*ret;'''
b='''   double ret=-1e20;
   for(int i=0;i<n;i++)ret=max(ret,g(k,cut[i])-g(cut[i],cut[i]));
   score+=.66*ret;'''
c='''   if(n>=3)score+=.65*g(k,base);
   if(k&&k<N&&a&&a<N){
    int x=s.p[a-1],y=s.p[k];
    score-=.55*min(WindowPenalty::distance(y,a),WindowPenalty::distance(x,k-1))*pressure;
    score-=.55*tax[x][y];
   }'''
v={'outlook':future(a),'rebound':future(b),'tolls':future(c)}
compile_cases(v,sys.argv[1:])

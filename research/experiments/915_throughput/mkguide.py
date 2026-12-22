#!/usr/bin/env python3
"""mkguide.py SRC OUT : Crowd plus link odds from the priced path model. TUNE = comma list:
0 use odds for lists, 1 weight of log odds in the ranking, 2 weight of the old ranking, 3 shortlist length, 4 incoming lists by odds, 5 rounds, 6 steps, 7 beta"""
import sys
s=open(sys.argv[1]).read();g=open('eax/guide.h').read()
def rep(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b)
g=g.replace('void curves(const int*p)','void curves(const int*p)')
helper='''
static double gk[16]={1,.37,1,13,1,6,12,10};
static void readTune(){const char*e=getenv("TUNE");if(!e||!*e)return;int i=0;while(*e&&i<16){char*q;gk[i++]=strtod(e,&q);e=*q?q+1:q;}}
static Guide guide;
'''
rep('static vector<vector<int>>preferred;\n',g+helper+'static vector<vector<int>>preferred;\n')
# lists by odds
rep(''' PREF.assign((size_t)N*24,0);
 PREFN.assign(N,0);''',''' if(gk[0]&&guide.ready)for(int a=0;a<N;a++){
  auto&row=preferred[a];row.clear();for(int b=0;b<N;++b)if(canBeAdj(a,b))row.push_back(b);
  int count=min(24,int(row.size()));const float*o=guide.odds[a];
  partial_sort(row.begin(),row.begin()+count,row.end(),[&](int x,int y){return o[x]>o[y];});row.resize(count);
 }
 PREF.assign((size_t)N*24,0);
 PREFN.assign(N,0);''')
rep('''  value=(1.-blend)*value*(r*4.9)+blend*fresh-drop*(i+1==j);''','''  value=((1.-blend)*value*(r*4.9)+blend*fresh)*gk[2]-drop*(i+1==j);
  if(guide.ready)value+=gk[1]*log(guide.odds[u][v]+1e-7);''')
rep('''   double x=weight[u][v]-alpha*res[u];int t=min(11,n);''','''   double x=gk[4]&&guide.ready?guide.odds[u][v]:weight[u][v]-alpha*res[u];int t=min(11,n);''')
rep('const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);','const unsigned shortlist=N<50?0u:(4*arcs<N?6:(int)gk[3]);')
rep('''   swap(weight[i][j],weight[j][i]);swap(dead[i][j],dead[j][i]);''','''   swap(weight[i][j],weight[j][i]);swap(dead[i][j],dead[j][i]);swap(guide.odds[i][j],guide.odds[j][i]);''')
rep(''' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));''',''' if(heat>.5&&N>=50){edgePrices(1.0/max(1.0,Qsum+s.G));guide.run(s.p.data(),s.G);makeCandidates();}''')
g2=''' bool ready=false;
 void run(const int*p,double g);
'''
s=s.replace(' double T[506],Q[506];\n',' double T[506],Q[506];\n'+g2,1)
s=s.replace('static Guide guide;\n','''static Guide guide;
void Guide::run(const int*p,double g){if(!gk[0]&&!gk[1])return;beta=gk[7];start(1/(Qsum+max(g,88.*(N-1))));curves(p);weights();int R=gk[5];
 for(int r=0;r<=R;r++){nodes();solve((int)gk[6],8);if(r<R)messages(.6),meanCurves(.8);}finish();ready=true;}
''',1)
rep('int main(){','int main(){readTune();')
open(sys.argv[2],'w').write(s)

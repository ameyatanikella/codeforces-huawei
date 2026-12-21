from talon import *
def nightjar(z):
 z=z.replace('static bool retried;','''// Remember removed links during an unfinished sequence. Discourage
// spending a continuation on reconstructing the previous route.
static int removed[505][505],atLevel[505][505],branchID;
static bool retried;''')
 z=z.replace(' turn(s,w,m,v);room-=v*pressure;',''' if(depth==prevDepth)++branchID;
 for(int k:{m.a,m.b,m.c+1}){
  int i=k?s.p[k-1]:N,j=k<N?s.p[k]:N;
  removed[i][j]=branchID;
  atLevel[i][j]=depth;
 }
 turn(s,w,m,v);room-=v*pressure;''')
 z=z.replace('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,weightR*opt);
    auto recycled=[&](int i,int j){return removed[i][j]==branchID&&atLevel[i][j]>=depth;};
    if(recycled(xi,yj)||recycled(xj,yk)||recycled(xk,yi))gain-=.36*scal;''')
 assert 'auto recycled=' in z and 'removed[i][j]=branchID' in z
 return z
if __name__=='__main__':
 z=swift(rook())
 ship('nightjar',nightjar(z),350)
 (b/'heron.cpp').write_text(nightjar(talon(z)))

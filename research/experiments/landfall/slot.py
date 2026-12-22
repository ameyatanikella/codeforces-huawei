from build import *
# Place the third cut within the range where u->v can join. When i>j,
# the two endpoints move to i+j-k-1 and i+j-k. For i<j a central block
# slides rigidly. Intersect the windows of its two ends.
def clip(s):
 s=replace(s,' if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;',' if(i<j&&(side?WindowPenalty::distance(v,i)>8:WindowPenalty::distance(u,j-1)>8))return false;')
 s=replace(s,' if(mn>mx)return false;\n int k=side?min(mx,j+gap):max(mn,i-gap);',''' if(i>j){
  mn=max(mn,i+j-8-hi[v]);mx=min(mx,i+j+7-lo[u]);
 }else if(side)mx=min(mx,j+8+min(hi[x]-i,hi[y]-j+1));
 else mn=max(mn,i-8+max(lo[x]-i,lo[y]-j+1));
 if(mn>mx)return false;
 int k=clamp(side?j+gap:i-gap,mn,mx);''')
 return s
def plus(s):
 s=replace(s,'  if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;', '''  if(left&&(side?(x+1<lo[v]-8||x+1>hi[v]+8):(y-1<lo[u]-8||y-1>hi[u]+8)))return false;''')
 return replace(s,' int b=m.b=left?(side?y:x+1):min(x,max(y+1,z));',''' int b=m.b=left?(side?y:x+1):min(x,max(y+1,z));
 if(!left){
  int l=max(y+1,x+y-7-hi[v]),h=min(x,x+y+8-lo[u]);
  if(l>h)return false;
  b=m.b=clamp(b,l,h);
 }''')
s=Path('research/sources/former_names/solver_eddy.cpp').read_text()
save('strait',clip(s))
save('channel',plus(clip(s)))

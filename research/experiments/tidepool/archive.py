from build import *
h=Path('research/sources/former_names/solver_hawser.cpp').read_text()
# Both proposal paths can draw their block from the common adjacency
# graph of the walk and its donor. The fan can inspect nearby cuts too.
def fan(s):
 return replace(s,' int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;', ''' if(!(e>>16)&&recent.count>=4&&int(a>>46&7)<oldP){
  int ref=(a>>56)*recent.count>>8;
  gap=1;
  if(side){while(j+gap<N&&recent.next[s.p[j+gap-1]][ref]==s.p[j+gap])++gap;}
  else{while(i>gap&&recent.next[s.p[i-gap-1]][ref]==s.p[i-gap])++gap;}
 }
 int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;''')
# If the sampled join is present, follow the common path to the
# actual point of disagreement. This can introduce a new connection at
# its boundary while protecting the part in common.
def boundary(s):
 return replace(s,'  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;', '''  int ref=((r>>56)*recent.count)>>8;
  v=recent.next[u][ref];
  while(v>=0&&x+1<N&&s.p[x+1]==v){
   u=v;x++;v=recent.next[u][ref];
  }
  if(v<0)return false;''')
save('cordage',fan(h))
save('bowsprit',boundary(h))

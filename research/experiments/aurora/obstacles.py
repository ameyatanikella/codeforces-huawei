# Compute the legal positions for a direct insertion at rerank time.
# Keep the rest of the distribution intact. In particular, a blocked
# endpoint may still be reached when an entire block is moved.
change(' int*row=PREF.data()+24*u;', ''' int*row=PREF.data()+24*u;
 int first=lo[u],last=hi[u];
 for(int p:pred[u])first=max(first,s.pos[p]+1);
 for(int p:succ[u])last=min(last,s.pos[p]-1);''')
change('  int dv=WindowPenalty::distance(v,i+(i<j)),du=WindowPenalty::distance(u,j-(i<j));','''  int dv=WindowPenalty::distance(v,i+(i<j)),du=max(0,i<j?j-1-last:first-j);
  du=max(du,WindowPenalty::distance(u,j-(i<j)));
  if(i<j){
   for(int x:pred[v])dv=max(dv,s.pos[x]-i);
  }else{
   for(int x:succ[v])dv=max(dv,i+1-s.pos[x]);
  }''')

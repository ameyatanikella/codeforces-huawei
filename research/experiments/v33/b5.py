exec(open('b4.py').read().rsplit('put()',1)[0])
# At the pivot, price the input and output consumed by the candidate with the
# directional change in context. Add penalties for transit without crossing.
rep(' int at=upper_bound(w.prefix,w.prefix+N+1,r.range(w.total))-w.prefix-1;', ''' int at=w.total?upper_bound(w.prefix,w.prefix+N+1,r.range(w.total))-w.prefix-1:r.range(N);''')
rep(' bool plus=at<w.LOK[at];',' bool plus=w.total?at<w.LOK[at]:r.range(2);')
rep(' int d=w.D[at]/w.weight[at];',' int d=w.total?w.D[at]/w.weight[at]:1;')
rep('  if(soft&&(iters&(every-1))==7&&win.total&&fraction>=beginS){','  if(soft&&(iters&(every-1))==7&&fraction>=beginS){')
rep('  if(plus?lo[x]>at+2:hi[y]<at-2)continue;', '''  if(plus?lo[x]>at+2:hi[y]<at-2)continue;
  if(plus?(!pred[x].empty()&&s.pos[pred[x][0]]>=at):(!succ[y].empty()&&s.pos[succ[y][0]]<=at))continue;''')
rep('  merit-=betaS*cost*price*INV_B;', '''  merit-=betaS*cost*price*INV_B;
  merit+=.7*(bid[x]+res[y]);''')
put()

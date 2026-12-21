from build import *
anchor='   for(int side=0;side<2;side++){\n    int k=side?k1:k0;'
# After binding xi -> yj, the other required arcs are xj -> yk and
# xk -> yi. A third cut suggested by either end can move two arbitrarily
# long blocks. Accept only the cyclic (not split) reconnection.
def tri(s,kind):
 h='''   if(gap>1){
    auto ok=[&](int k){return k!=a&&k!=b&&((a<k&&k<b)==(i>j));};
    int l=k0,r=k1;
    if(xj<N)for(int t=0;t<min(stepK,PREFN[xj]);t++){
     int q=s.pos[PREF[xj*24+t]&65535];
     if(ok(q)&&q!=r&&abs(q-a)>1&&abs(q-b)>1){l=q;break;}
    }
    if(yi<N)for(int t=0;t<min(invK,nr[yi]);t++){
     int q=s.pos[invQ[yi][t]]+1;
     if(ok(q)&&q!=l&&abs(q-a)>1&&abs(q-b)>1){r=q;break;}
    }
    k0=l;k1=r;
   }
'''
 if kind=='deep':h=h.replace('if(gap>1)','if(gap>1&&depth<prevDepth)')
 return replace(s,anchor,h+anchor)
save('tack',tri(base,'deep'))
# Independent variant. If one edge starts or ends inside an active
# coalition, try displacing the coalition on the second trip through
# the shortlist. Preserve the unit rotations and all acceptance tests.
z='   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'
save('gimbal',replace(base,z,'''   int left=gap,right=gap;
   if(gap>1){
    left=max(gap,coalBwd[xi]);right=max(gap,coalFwd[yj]);
   }
   int k0=i>j?max(a+1,b-left):max(0,a-left),k1=i>j?min(b-1,a+right):min(N,b+right);'''))

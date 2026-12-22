// Add a second pair of crossed cuts. In their current order a < b < c < d,
// the opposite cut pairs (a,c), (b,d) exchange destinations. The middle
// segment is unchanged apart from a translation.
  if((yoke.mode&1)&&(!(yoke.mode&2)||!more.b)&&(!(yoke.mode&4)||depth<prevDepth)
   &&(!(yoke.mode&8)||depth==prevDepth)&&(!(yoke.mode&2048)||!(tick&3))){
   int hmax=yoke.mode&32?4:yoke.mode&1024?1:2;
   bool archive=yoke.mode&16;
   int used[12]={},seen=0;
   CALLS
   auto cross=[&](int k){
    if(abs(g-k)<2||k<=0||k>=N)return false;
    for(int i=0;i<seen;i++)if(k==used[i])return false;
    used[seen++]=k;
    int x=min(g,k),y=max(g,k);
    int A=s.p[x-1],U=s.p[x],C=s.p[y-1],V=s.p[y];
    uint32_t first=junction[A][V]+junction[C][U],lost=junction[A][U]+junction[C][V];
    double slope=.001*s.invQG;
    double prime=room+slope*(int(first&524287)-int(lost&524287))-2.e-6*(int(first>>19)-int(lost>>19));
    if(yoke.mode&512&&prime<bound-.48*scal)return false;
    float *fa=relief.rebate[A],*fc=relief.rebate[C];
    double reb=relief.strength?(fa[V]+fc[U]-fa[U]-fc[V]):0.;
    auto weak=[&](int a,int b){
     if(a==N||b==N)return 0.;
     auto q=junction[a][b];
     return res[a]+bid[b]-(q&524287)*slope+(q>>19)*.000002;
    };
    for(int f=0;f<2;f++){
     int l=1,r=1;
     if(yoke.mode&64){
      l=f?coalBwd[A]:coalFwd[U];r=f?coalBwd[C]:coalFwd[V];
     }
     if(yoke.mode&128)l=r=1+((tick+x+y+f)%3);
     int b=f?x:x+l,a=b-l,d=f?y:y+r,c=d-r;
     if(a<0||b>=c||d>N)continue;
     if(!w.freeAll&&(w.HIK[a]+d-b>8||w.LOK[c]+c-a>8))continue;
     int p=f?a:b,q=f?c:d;
     int P=p?s.p[p-1]:N,I=s.p[p],Q=s.p[q-1],J=q==N?N:s.p[q];
     uint32_t plus=first+junction[P][J]+junction[Q][I],minus=lost+junction[P][I]+junction[Q][J];
     Move h;h.type=2;h.a=a;h.b=b;h.c=d-1;h.j=c;
     h.dGi=int(plus&524287)-int(minus&524287);h.dEi=int(plus>>19)-int(minus>>19);
     h.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
     // Each sum is over four entries of at most 100000 and 1000.
     double rem=room+h.dGi*slope-h.dEi*.000002-h.dC*(price*INV_B);
     int old=w.before(h);
     double refund=0.;
     if(relief.strength&&!(yoke.mode&256)){
      if(rem+old*pressure+reb+1.41*scal<=bound)continue;
      refund=reb+relief.rebate[P][J]+relief.rebate[Q][I]-relief.rebate[P][I]-relief.rebate[Q][J];
     }
     rem+=refund;
     if(rem+old*pressure<=bound)continue;
     int z=w.delta(s,h,old,[&](int j){return rem<=j*pressure+bound;});
     if(z==w.forbidden||rem<=z*pressure+bound)continue;
     double val=room+deltaF(s,h,1,price)+refund;
     double gain=val-z*pressure;
     if(gain<=bound)continue;
     array<ll,3> change{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};
     int ix=depth;while(ix<=prevDepth&&oldKey[ix]!=change)++ix;
     if(ix<=prevDepth)continue;
     VALIDATE
     if(gain>0){
      if(tide.avoid(s,h,gain)||!fourPrec(s,h))continue;
      applyMove(s,h);w.update(s,h,z);
      FINISH
      return true;
     }
     if(!depth||(yoke.mode&4096))continue;
     double opt=max({weak(A,V),weak(C,U),weak(P,J),weak(Q,I)});
     gain+=min(ceiling,weightR*opt);
     if(gain<=(branch?second:best)||!fourPrec(s,h))continue;
     // Both continuation kinds compete for the same retry.
     int left=s.p[a],right=s.p[d-1];
     if(tick-dead[left][right]<timeoutR)gain-=caution*scal;
     if(gain<=(branch?second:best))continue;
     if(gain>best){
      if(branch)backup=more,second=best,credit=remain;
      best=gain;more=h;remain=val;arg1=left;arg2=right;
     }else if(h.a!=more.a||h.b!=more.b||h.j!=more.j||h.c!=more.c){
      backup=h;second=gain;credit=val;
     }
     bound=max(bound,(branch?second:best)-ceiling);
    }
    return false;
   };
   if(archive){
    int t=chronicle.slot%max(recent.count,1);
    for(int j=0;j<recent.count&&seen<hmax*2;j++,t=t+1==recent.count?0:t+1){
     int a=recent.next[u][t],b=chronicle.parent[v][t];
     if((a>=0&&cross(s.pos[a]))||(b>=0&&cross(1+s.pos[b])))return true;
    }
   }else{
    for(int j=0;j<hmax;j++){
     if(j<limit&&cross(s.pos[PREF[24*u+j]&65535]))return true;
     if(j<n&&cross(s.pos[invQ[v][j]]+1))return true;
    }
   }
  }

  // Two cuts, one after an expensive tail and one before a preferred
  // head. Expose both sides of each cut to the interleaving search.
  if(focus){
   int u=s.p[x],y=x+1;
   int cnt=min(16,PREFN[u]);
   if(!cnt)return false;
   for(int j=0;j<8;j++){
    int z=s.pos[PREF[24*u+r.range(1+r.range(cnt))]&65535];
    if(z!=x+1&&abs(z-x)<width-2){y=z;break;}
   }
   if(y==x+1)return false;
   int left=min(x+1,y),right=max(x+1,y);
   l=clamp(left-r.range(width-right+left),0,max(0,N-width));
   h=min(l+width,N);
   int cut[5]={x+1,y,x+1,y,clamp(x+1,l+1,h-1)};
   if(r.range(2))swap(cut[2],cut[3]);
   if(focus==2)swap(cut[0],cut[2]),swap(cut[1],cut[3]);
   if(focus==3)cut[0]=cut[1]=left,cut[2]=cut[3]=right;
   for(int t=0;t<count;t++){
    int g=cut[t];
    bool back=t==4?r.range(2):focus==3?!(t&1):(g==x+1)==(t<2);
    int lo0=g,hi0=g;
    double best=-1.e9;int A=g,B=g;
    for(int d=1;d<=length;d++){
     if(back)--lo0;else ++hi0;
     if(lo0<l||hi0>h)break;
     bool free=true;
     for(int j=1;j<=k;j++)if(lo0<b[j]&&hi0>a[j])free=false;
     if(!free)break;
     int i=s.at(lo0-1),j=s.at(hi0);
     auto wgt=[&](int v,int z){return sv(v,z)*s.invQG-.002*rv(v,z);};
     double fee=wgt(i,j)-wgt(i,s.p[lo0])-wgt(s.p[hi0-1],j);
     double z=fee+scal*(.36*shock[r.next()&65535]-.045*d);
     if(z>best)best=z,A=lo0,B=hi0;
    }
    if(A<B)++k,a[k]=A,b[k]=B;
   }
   return k>=2&&solve(s,w,r,l,h,k,invT,price,pressure,stop);
  }

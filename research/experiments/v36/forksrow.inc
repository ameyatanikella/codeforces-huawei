    if(probe&&gain>-extension-.45*scal&&precedenceBlock(s,h)){
     bool first=true;
     for(int r=0;r<numSamples;r++){
      Move e=candidates[r].h;if(e.a==h.a&&e.b==h.b&&e.c==h.c)first=false;
     }
     if(first){
      Choice &a=candidates[numSamples++];a.h=h;a.val=val;
      auto count=[&](int a,int b){
       int f=0;if(a>=N||b>=N)return f;
       for(int z=0;z<recent.count;z++)f+=recent.next[a][z]==b;
       return f;
      };
      auto due=[&](int a,int b){return max(-1.,min(2.,toll*tax[a][b]/scal));};
      auto cred=[&](int a,int b){return max(-2.,min(2.,weak(a,b)/scal));};
      double a0=cred(xi,yj),a1=cred(xj,yk),a2=cred(xk,yi);
      double l1=log(double(C-L)),l2=log(double(D-C));
      int freq0=count(xi,yj)+count(xk,yi)+count(xj,yk);
      int freq1=count(xi,yi)+count(xk,yk)+count(xj,yj);
      double f[]={
        (val-pressure*p)/scal, min(ceiling,weightR*opt)/scal,opt/scal,
        double(tick-dead[x][y]<timeoutR),gain/scal, double(z<limit?z:z-limit),
        double(h.dC)*price*INV_B/scal,h.dGi*.001*s.invQG/scal,h.dEi*.000002/scal,pressure*p/scal,
        l1+l2,min(l1,l2), double(D-L)/N, double(i>j),double(side),double(i==g), double(gap),
        a0,a1,a2, due(xi,yj),double(freq0)/16.,double(freq1)/16., double(count(xi,yj))/16.,
        double(trust[xi])/16.,low/scal,room/scal,extension/scal,nowFrac,price,
        double(val-pressure*p>floor0&&gain>-extension),double(p!=0),double(k==0||k==N||i==N||j==0)
      };
      static_assert(sizeof(f)==33*sizeof(double));
      copy_n(f,33,a.features);
     }
    }

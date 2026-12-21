// A fixed set of separated slots makes both outside neighbors constant.
// Estimate the bill from the first variation, then charge the exact bill
// and recheck all arcs before committing any assignment.
static void assignGaps(State&s,RNG&r,double deadline,bool blocks){
 if(N<8)return;
 int tries=0,changes=0,wins=0;
 while(elapsed()<deadline){
  ++tries;
  int h=blocks?1+r.range(4):1;
  int pos[24],k=0;bool mark[505]={};
  for(int j=0;j<96&&k<24;j++){
   int q=r.range(N-h+1);
   if(mark[q])continue;
   if(!blocks){
    bool antichain=true;
    for(int i=0;i<k;i++)if(isAnc(s.p[pos[i]],s.p[q])||isAnc(s.p[q],s.p[pos[i]])){antichain=false;break;}
    if(!antichain)continue;
   }
   pos[k++]=q;fill(mark+max(0,q-h),mark+min(q+h+1,N),true);
  }
  if(k<4)continue;
  sort(pos,pos+k);
  double price=1;
  for(int retry=0;retry<2;retry++){
   vector<double>v(k*k,-1e9);
   for(int i=0;i<k;i++){
    int q=pos[i],l=0,r=N-h;
    for(int j=q;j<q+h;j++){
     int u=s.p[j];
     l=max(l,lo[u]-j+q);r=min(r,hi[u]-j+q);
     for(int p:pred[u])if(s.pos[p]<q)l=max(l,s.pos[p]+1);
     for(int p:succ[u])if(s.pos[p]>=q+h)r=min(r,s.pos[p]-h);
    }
    auto wt=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
    ll o=s.PO[q+h]-s.PO[q],pin=s.PP[q+h]-s.PP[q];
    for(int j=0;j<k;j++){
     int p=pos[j];if(p<l||p>r)continue;
     double joined=wt(s.at(p-1),s.p[q])+wt(s.p[q+h-1],s.at(p+h));
     v[i*k+j]=joined-price*INV_B*(s.PO[p]*pin+o*(s.PP[N]-s.PP[p+h]));
    }
   }
   auto m=assignment(v,k,-1);auto t=s.p;
   for(int i=0;i<k;i++)copy_n(s.p.data()+pos[m[i+1]-1],h,t.data()+pos[i]);
   if(t==s.p||!validOrder(t))break;
   changes++;
   if(scoreF(t)<=s.F()+1e-12)break;
   if(fullCost(t)<=B){s.init(t);wins++;break;}
   price*=1.8;
  }
 }
 fprintf(stderr,"%d %d %d\n",tries,changes,wins);
}

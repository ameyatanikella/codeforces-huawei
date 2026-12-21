 State a=t;
 double top=0;long long tested=0,firsts=0,holes=0;
 int bestCut[6]={};
 auto paired=[&](int i,int k,int l){
   Move m{0,i,k,l-1};deltaBlock(t,m);applyMove(a,m);++firsts;
   auto probe=[&](int x,int y,int z){
     ++tested;
     Move h{0,x,y,z-1};deltaBlock(a,h);
     ll dg=a.Gi-t.Gi+h.dGi,dr=a.Ei-t.Ei+h.dEi,dc=a.cost-t.cost+h.dC;
     double b=-2.e-6*dr-dc*INV_B;
     if(t.cost+dc>B||alpha*dg+b<=top+1e-14)return;
     if(!precedenceBlock(a,h))return;
     double q=logq(a.G+h.dGi*.001)-logq(t.G)+b;
     if(q<=top+1e-14)return;
     State cand=a;applyMove(cand,h);
     if(!validOrder(cand.p)||fullCost(cand.p)>B||fabs(cand.F()-base-q)>1.e-10)abort();
     top=q;int cuts[6]={i,k,l,x,y,z};copy_n(cuts,6,bestCut);
   };
   auto left=[&](int x){return x-lo[a.p[x]];};
   auto right=[&](int x){return hi[a.p[x]]-x;};
   int ctr=i+l-k;
   for(int g:{i,ctr,l}){
    // Left boundary at g. Extend X right and maintain its minimum slack.
    int q=N;
    for(int y=g+1;y<N;y++){
     q=min(q,right(y-1));if(!q)break;
     for(int z=y+1;z<=N&&z-y<=q&&left(z-1)>=y-g;z++)probe(g,y,z);
    }
    // Center at g. The maximum right boundary cannot increase as X grows.
    q=N;
    for(int x=g-1;x>=0;x--){
     q=min(q,right(x));if(!q)break;
     for(int z=g+1;z<=N&&z-g<=q&&left(z-1)>=g-x;z++)probe(x,g,z);
    }
    q=N;
    for(int y=g-1;y>0;y--){
     q=min(q,left(y));if(!q)break;
     for(int x=y-1;x>=0&&y-x<=q&&right(x)>=g-y;x--)probe(x,y,g);
    }
   }
   Move inv{0,i,ctr,l-1};deltaBlock(a,inv);applyMove(a,inv);
 };

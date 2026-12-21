  double zeta[M],a0[M],b0[M];
  for(int i=0;i<=m;i++)zeta[i]=0;
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   double q=arc(job[i].last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];
   if(i==j||j==(i==m?0:i+1)){pairing[i][j]=-1e6;continue;}
   int k=i==m?0:i+1;
   if(i==m||j==m){
    if(i==m&&job[j].early>0)q=-1e6;
    if(j==m&&job[i].late+job[i].len<r-l)q=-1e6;
   }else if(job[i].early+job[i].len>job[j].late||job[i].late+job[i].len<job[j].early||job[i].pred.has(j))q=-1e6;
   else{
    int L=pi[k],R=pi[j];
    double e0=max(0,max(job[j].early-L,L-job[j].late));
    double e1=max(0,max(job[i].early+job[i].len-R,R-job[i].late-job[i].len));
    double shift=abs(L-R);
    int l0=min(k,j),r0=max(k,j);
    ll O=po[r0]-po[l0],P=pp[r0]-pp[l0];
    double y0=job[j].o*P-job[j].p*O,y1=O*job[i].p-P*job[i].o;
    if(k>j)y0=-y0,y1=-y1;
    q-=potDist*unit*shift/40;
    q-=min(potCost*clamp(y0*INV_B,-.3*unit,unit)+potWindow*unit*min(3.,e0),
           potCost*clamp(y1*INV_B,-.3*unit,unit)+potWindow*unit*min(3.,e1));
   }
   pairing[i][j]=q;
  }
  for(int pass=0;pass<rounds;pass++){
   for(int i=0;i<=m;i++)a0[i]=b0[i]=-1.4*unit;
   for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
    int p=j?j-1:m;double q=pairing[i][j]+zeta[p]-zeta[i];
    a0[i]=max(a0[i],q);b0[p]=max(b0[p],q);
   }
   for(int i=0;i<=m;i++){
    zeta[i]+=eta0*(a0[i]-b0[i]);
    regret[i]=(a0[i]+b0[i])*.5;
   }
  }
  for(int i=0;i<=m;i++)share[i]+=zeta[i];

// For a directed assignment cover, change exactly two outgoing rows by
// interchanging their heads. Only covers with two cycles can then be tours.
// With the dummy removed, each such reconnection inserts a cyclic rotation of
// the secondary ring into the primary path. Window screening below is exact.
struct Audit{
 long long covers=0, cuts=0, windows=0, legal=0, wins=0;
 double high=0;
 void patch(const V&perm,double base){
   int seen[501]={},x=n;
   V a,b;
   while((x=perm[x])!=n){a.push_back(x);seen[x]=1;}
   int m=int(a.size()),k=n-m;
   if(!k)return;
   int h=0;while(seen[h])h++;
   x=h;do{b.push_back(x);x=perm[x];}while(x!=h);
   if(int(b.size())!=k)return;
   ++covers;cuts+=(m+1)*k;
   // At cut i, a[t] ends at t if t<i, otherwise at t+k.
   int lower=0,upper=m;
   for(int t=0;t<m;t++){
     int y=a[t];
     if(t<lo[y]||t>hi[y])upper=min(upper,t);
     if(t+k<lo[y]||t+k>hi[y])lower=max(lower,t+1);
   }
   if(lower>upper)return;
   // Every vertex in the rotated ring must hit its window at i+offset.
   V q(n);
   for(int z=0;z<k;z++){
     int left=lower,right=upper;
     for(int j=0;j<k && left<=right;j++){
       int y=b[(z+j)%k];
       left=max(left,lo[y]-j);right=min(right,hi[y]-j);
     }
     for(int i=left;i<=right;i++){
       ++windows;
       copy_n(a.begin(),i,q.begin());
       copy(b.begin()+z,b.end(),q.begin()+i);
       copy_n(b.begin(),z,q.begin()+i+k-z);
       copy(a.begin()+i,a.end(),q.begin()+i+k);
       double sc=points(q);
       if(sc>=0)++legal;
       if(sc>base+1e-9)++wins;
       high=max(high,sc);
     }
   }
 }
};

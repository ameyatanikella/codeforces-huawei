// Sorting clamped ranks preserves every prefix that can appear in a legal
// order. A changed prefix either had a job too early or lacked a due job.
static void projectTimes(int16_t *p,int n,int tie){
 int rank[505];
 for(int i=0;i<n;i++){
  int v=p[i],k=clamp(i,lo[v],hi[v]);
  int value=3*k+(i<k?tie:i>k?-tie:0);
  int j=i;
  while(j&&rank[j-1]>value)p[j]=p[j-1],rank[j]=rank[j-1],--j;
  p[j]=v;rank[j]=value;
 }
}

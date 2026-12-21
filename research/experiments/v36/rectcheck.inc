static Rectangles rect;
int main(){
 long long tried=0,legal=0,positive=0,maxtaken=0;
 for(int z=0;z<1200;z++){
  int n=2+randomBits.range(18);
  State s=generateCase(n,z,z%6==2);
  int present[21][21][21][21]={};
  double best[22]={};vector<int>out;
  auto before=rect.hops;
  double gain=rect.optimize(s,out,[&](int a,int b,int c,int d,ll bill,double delta){
    assert(0<=a&&a<b&&b<c&&c<d&&d<=n);
    assert(++present[a][b][c][d]==1);
    vector<int> p=s.p;
    reverse(p.begin()+a,p.begin()+b);reverse(p.begin()+b,p.begin()+c);reverse(p.begin()+c,p.begin()+d);
    reverse(p.begin()+a,p.begin()+d);
    assert(validOrder(p));
    assert(fullCost(p)-s.cost==bill);
    assert(abs(tangent(s,p)-delta)<1.e-11);
  });
  maxtaken=max(maxtaken,rect.hops-before);
  for(int d=1;d<=n;d++){
   best[d]=best[d-1];
   for(int a=0;a<d;a++)for(int b=a+1;b<d;b++)for(int c=b+1;c<d;c++){
    vector<int>p=s.p;
    rotate(p.begin()+a,p.begin()+c,p.begin()+d);
    rotate(p.begin()+a+d-c,p.begin()+b+d-c,p.begin()+d);
    bool ok=validOrder(p);
    tried++;legal+=ok;
    assert(present[a][b][c][d]==ok);
    if(!ok)continue;
    double v=tangent(s,p);
    best[d]=max(best[d],best[max(0,a-1)]+v);
    positive+=v>1.e-12;
   }
  }
  assert(validOrder(out));
  assert(abs(tangent(s,out)-gain)<1.e-11);
  assert(abs(best[n]-gain)<1.e-11);
 }
 printf("1200 exact packing comparisons, %lld total exchanges, %lld legal, %lld positive. Largest packing %lld.\n",tried,legal,positive,maxtaken);
}

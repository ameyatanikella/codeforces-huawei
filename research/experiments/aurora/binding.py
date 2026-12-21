inject(' vector<pair<string,vector<int>>>seeds;', r''' if(N==3){
  State a,b;a.init({0,1,2});b=a;
  initQ(6);
  net.n=2;
  int x[3]={1,0,2},y[3]={0,2,1};
  copy_n(x,3,net.p[0]);copy_n(y,3,net.p[1]);
  net.solve(a,.3);
  static Band test;
  fill_n(test.brk,N,1);
  for(int i=0;i<6;i++)test.scan(b,rng,0,3,i%2,.4);
  if(overNet==0||overBeam==0||a.cost!=B||b.cost!=B||a.p!=vector<int>({0,2,1})||a.p!=b.p)return 1;
  fprintf(stderr,"Trellis retries %d Band repricings %d final costs %lld %lld budget %lld\n",overNet,overBeam,a.cost,b.cost,B);
  puts("1 3 2");return 0;
 }''')

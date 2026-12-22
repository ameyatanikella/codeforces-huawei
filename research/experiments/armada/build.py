from pathlib import Path
s=Path('research/sources/former_names/solver_flotilla.cpp').read_text()
i=s.index(' int m=1+r.range(4),a[36]')
j=s.index(' for(int h=0;h<n;h++){',i)
s=s[:i]+''' // Select two neighborhoods around a promising connection. Within
 // each, prefer pieces whose two external edges have poor alternatives
 // in the current ordering relative to the assignment prices.
 int m=1+r.range(1+r.range(5)),a[36],n=0;
 bool used[505]={};
 auto f=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 int u=BADN?r.range(2)?BADA[r.range(BADN)]:r.range(N):r.range(N);
 int c=s.pos[u]+1,d=s.pos[tableQ[u][r.range(32)]&65535];
 int w0=16+r.range(60);
 for(int h=0;h<60&&n<36;h++){
  double low=1e6;int pos=-1;
  for(int z=0;z<4;z++){
   int i=h<2?(h?d:c):((h&1)?c:d)+r.range(2*w0+1)-w0;
   if(i<0||i+m>N)continue;
   int j=i;while(j<=i+m&&!used[j])j++;
   if(j<=i+m)continue;
   auto loss=[&](int k){
    if(!k||k==N)return 0.;
    int a=s.p[k-1],b=s.p[k];return f(a,b)-res[a]-bid[b];
   };
   double q=loss(i)+loss(i+m);
   if(q<low)low=q,pos=i;
  }
  if(pos>=0)fill(used+pos,used+pos+m+1,true),a[n++]=pos;
 }
 if(n<3)return false;
 vector<double>v(n*n,-1e9);
'''+s[j:]
s=s.replace('shock[r.range(65536)]/invT','1.35*shock[r.range(65536)]/invT')
Path('research/sources/former_names/solver_armada.cpp').write_text(s)

#include <bits/stdc++.h>
using namespace std;using ll=long long;
static void synth(){
 uint64_t z=77;auto u=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return double(z>>11)/9007199254740992.;};
 int n=497;string t;char q[64];
 vector<int>h(n);for(int i=0;i<n;i++)h[i]=i;
 for(int i=n-1;i>0;i--)swap(h[i],h[int(u()*(i+1))]);
 vector<ll>x(n),y(n),w(n);ll c=0,k=1000;
 for(int i=0;i<n;i++)x[i]=1+u()*3000,y[i]=1+u()*200,w[i]=1+u()*200;
 for(int a:h)c+=y[a]*k+w[a]*x[a],k+=x[a];
 snprintf(q,64,"%d 1000 %lld\n",n,c*2);t+=q;
 for(int i=0;i<n;i++){snprintf(q,64,"%.3f %lld %lld %lld\n",u()*100,x[i],y[i],w[i]);t+=q;}
 for(int i=0;i<n*n;i++){double a=u();snprintf(q,64,"%.3f ",i%(n+1)?a*a*99:0.);t+=q;}
 for(int i=0;i<n*n;i++){snprintf(q,64,"%.3f ",i%(n+1)?u():0.);t+=q;}
 snprintf(q,64,"%d\n",n);t+=q;
 for(int e=0;e<n;e++){int i=u()*n,j=u()*n;if(i==j)j=(i+1)%n;if(i>j)swap(i,j);snprintf(q,64,"%d %d\n",h[i]+1,h[j]+1);t+=q;}
 vector<int>l(n),r(n);
 for(int i=0;i<n;i++)l[h[i]]=max(1.,i+1-u()*n*.45),r[h[i]]=min(1.*n,i+1+u()*n*.45);
 for(int i=0;i<n;i++){snprintf(q,64,"%d %d\n",l[i],r[i]);t+=q;}
 fputs(t.c_str(),stdout);
}
int main(){synth();}

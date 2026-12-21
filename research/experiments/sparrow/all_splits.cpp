#include <algorithm>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <string>
using namespace std;
using ll=long long;
static constexpr int S=256;
string name0[S];
ll tab[25][S],pos0[S],tot[S],samples=0;
struct Pool{
 int lo,hi,drop,lead;
 ll same=0,both=0,first=0,second=0,multiples=0,plus=0;
 double center;
 double train=0,hold=0;
 Pool(int l,int h,int skip):lo(l),hi(h),drop(skip),lead(-1){
  ll sum=0;
  for(int i=lo;i<hi;i++)if(i!=drop){
   sum+=tot[i];
   if(lead<0||tot[i]>tot[lead])lead=i;
  }
  center=double(sum)/(hi-lo-(drop>=0))/1.e10;
 }
 void add(){
  int m=-1,j=-1,tie=0;
  ll a=-(1LL<<55),b=a;
  for(int i=lo;i<hi;i++){
   if(i==drop)continue;
   ll l=pos0[i],r=tot[i]-l;
   if(l>a)a=l,m=i,tie=0;
   else if(a==l)tie++;
   if(r>b)b=r,j=i;
  }
  multiples+=bool(tie);same+=m==j;first+=m==lead;second+=j==lead;both+=m==lead&&j==lead;
  train+=double(a);hold+=double(tot[m]-a);
  plus+=tot[m]-a>0;
 }
 void show(){
  cout<<lo+1<<" "<<hi<<" "<<(drop<0?"-":name0[drop])<<" "<<name0[lead]<<" "
      <<fixed<<setprecision(6)<<double(same)/samples<<" "<<double(first)/samples<<" "
      <<double(second)/samples<<" "<<double(both)/samples<<" "
      <<train/samples*25/12/1.e10-center<<" "<<hold/samples*25/13/1.e10-center<<" "<<multiples<<"\n";
 }
};
vector<Pool>q;
int n;
void each(int i,int rem){
 if(!rem){++samples;for(auto&t:q)t.add();return;}
 for(;i<=25-rem;i++){
  for(int j=0;j<n;j++)pos0[j]+=tab[i][j];
  each(i+1,rem-1);
  for(int j=0;j<n;j++)pos0[j]-=tab[i][j];
 }
}
int main(){
 if(!(cin>>n)||n<24||n>S)return 1;
 for(int i=0;i<n;i++){
  cin>>name0[i];
  for(int j=0;j<25;j++){
   if(!(cin>>tab[j][i]))return 2;
   tot[i]+=tab[j][i];
  }
 }
 int l,h;
 while(cin>>l>>h){
  if(l<1||h>n||h-l<3)return 3;
  q.emplace_back(l-1,h,-1);int chosen=q.back().lead;
  q.emplace_back(l-1,h,chosen);
 }
 each(0,12);
 if(samples!=5200300LL)return 4;
 cout<<"all "<<samples<<" splits\nfrom to omit leader same first second both training heldout ties\n";
 for(auto&t:q)t.show();
}

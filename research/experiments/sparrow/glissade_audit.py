from glissade import *
def auditsoft():
 z=(d/'skylift_audit.inc').read_text()
 def sub(a,p):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,p)
 sub('for(int t=0;t<8000;t++)','double error=0,variance=0;for(int t=0;t<4000;t++)')
 sub('8000 exact comparisons','4000 Gibbs comparisons')
 sub('  double y=w.solve','''  WindowPenalty win;w.window=&win;
  for(int i=0;i<N;i++){
   win.multiplier[i]=1+r.range(8);
   for(int j=0;j<N;j++)relief.rebate[i][j]=float(.01*r.uni());
  }
  w.temp=.008+.18*r.uni();w.fee=.0001+.003*r.uni();relief.strength=1;
  double y=w.solve''')
 sub('if(y<=w.bad/2||!validOrder(out))abort();','if(y<=w.bad/2)abort();')
 sub('   return g*.001*s.invQG-e*.000002-fullCost(u)*INV_B*price;', '''   double v=g*.001*s.invQG-e*.000002-fullCost(u)*INV_B*price;
   for(int i=0;i<N;i++){
    int a=u[i];
    if(i)v+=relief.rebate[u[i-1]][a];
    v-=w.fee*win.multiplier[a]*win.distance(a,i);
   }
   return v;''')
 sub('  double maxv=-1.e29;', '''  double constant=0;
  for(auto&b:pieces){
   ll o=0;
   for(int k=b.at;k<b.at+b.n;k++){
    int v=p[k];
    if(k>b.at)constant+=sv(p[k-1],v)*s.invQG-.002*rv(p[k-1],v)+relief.rebate[p[k-1]][v];
    constant-=o*PIN[v]*INV_B*price;o+=O[v];
   }
  }
  double total=-1.e29,sub=-1.e29;
  auto add=[&](double a,double b){return max(a,b)+w.temp*log1p(exp(-fabs(a-b)/w.temp));};
  double maxv=-1.e29;''')
 sub('    if(!validOrder(route))return;', '''    int pos[16];
    for(int i=0;i<N;i++){
     pos[route[i]]=i;if(win.distance(route[i],i)>8)return;
    }
    for(int i=0;i<N;i++)for(int j:succ[i])if(pos[i]>=pos[j])return;
    double a=val(route);total=add(total,a);if(route[0]!=p[0])sub=add(sub,a);''')
 sub('!got||fabs(val(out)-maxv)>1.e-7','!got||fabs(y+constant-total)>1.e-7')
 sub('t,N,val(out),maxv','t,N,y+constant,total')
 sub('  better+=','''  double pr=exp((sub-total)/w.temp);
  error+=int(out[0]!=p[0])-pr;variance+=pr*(1.-pr);
  better+=''')
 sub(' printf("4000 Gibbs',''' printf("first position error %.5f SD %.5f standardized %.4f\\n",error,sqrt(variance),error/sqrt(variance));
 if(fabs(error)>6*sqrt(variance))return 5;
 printf("4000 Gibbs''')
 return kagu().split('int main(){')[0]+buildpart(None,True)+'\n'+z
if __name__=='__main__':save('glissadeAudit',auditsoft())

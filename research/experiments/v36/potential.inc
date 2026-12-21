 struct Row{float z[30];};
 Row proj(const Line&t,const Ed&d,int m,int at){
  Mask a=t.rem;int i=d.job;a.del(i);Mask due=t.due;due.del(job[i].deadline);
  int base=a.first(),deadline=dueOrder[due.first()];
  Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
  Mask tails={a.a&~((a.a>>1)|(a.b<<63)),a.b&~(a.b>>1)};
  Mask tail=tails;
  tails.mark(i);heads.mark(m);
  if(heads.has(i+1)){heads.del(i+1);tails.del(i);}
  int extra=(prefix(at)&a).count();
  auto past=prefix(m);Mask used={~a.a&past.a,~a.b&past.b};
  int far=used.b?127-__builtin_clzll(used.b):63-__builtin_clzll(used.a);
  int time=job[deadline].late-at;
  double out=0,in=0,weak=0,minRisk=0;
  for(Mask u=tails;u;){int p=u.pop();out+=regret[p];minRisk=min(minRisk,regret[p]);}
  for(Mask u=heads;u;){int p=u.pop();int y=p?p-1:m;in+=regret[y];weak=min(weak,regret[y]);}
  double completion=0,first=value[i][base];int prev=i;
  Mask h={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
  for(;h;){int p=h.pop();int q=tail.pop();completion+=max(-unit,value[prev][p]);prev=q;}
  completion+=max(-unit,value[prev][m]);
  double max0=-2*unit,max1=-2*unit,max2=max0;
  Mask options={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
  auto ways=job[i].pref;
  ways.mark(deadline);if(i+1<m)ways.mark(i+1);
  for(Mask z=(options|ways)&a;z;){
   int y=z.pop();
   if(job[y].early>at||job[y].late<at||(time==0&&y!=deadline)||(job[y].pred&a))continue;
   ll c=0;
   for(Mask v=a&prefix(y);v;){
    int b=v.pop();c+=job[y].o*job[b].p-job[y].p*job[b].o;
   }
   double q=value[i][y]-c*INV_B;
   if(q>max0)max1=max0,max0=q;else max1=max(max1,q);
   if(y!=i+1)max2=max(q,max2);
  }
  int gap=at-base;
  Row v;
  double u=1./unit;
  double data[30]={d.raw*u,double(d.groups),double(gap),double(far+1-at)*.06,double(extra),out*u,in*u,weak*u,minRisk*u,regret[i]*u,
   completion*u,first*u,max0*u,max1*u,max2*u,
   (a.has(i+1)?1.:0.),(job[base].late-at<=1?1.:0.),double(time==0),double(time<3),double(time<8),min(2.,.06*(job[base].late-at)),
   double(tails.count()),sqrt(double(gap)),sqrt(double(far+1-at))*.35,abs(i+1-at)*.05,double(i+1==at),double(base==at),
   double(i==t.last+1),min(1.,abs(i+1-at)*.11)*max0*u,min(1.,.25*(m-at))*out*u};
  for(int j=0;j<30;j++)v.z[j]=clamp(data[j],-4.,5.);
  return v;
 }

# Crossed rendezvous. Previously an arc in the opposite direction was
# thrown away; now two packets pass each other and join in the middle.
change(' if(b+2>c)return false;', ''' bool back=b>c;
 if((!back&&b+2>c)||(back&&c+4>b))return false;''')
change(' int lo0=max({b+1,lo[u]-4,lo[v]-5}),hi0=min({c-1,hi[u]+6,hi[v]+5});',''' // In the crossed case the old order is X M1 M2 Y. The new
 // order is M1 Y X M2. X starts with v and Y ends with u.
 if(back){
  swap(a,c);swap(b,d);
  if(b+2>c)return false;
  for(int k=a;k<b;k++)for(int z:succ[s.p[k]])if(s.pos[z]>=c&&s.pos[z]<d)return false;
 }
 int offset=back?q-l:0;
 int lo0=max({b+1,lo[u]-4+offset,lo[v]-5+offset}),hi0=min({c-1,hi[u]+6+offset,hi[v]+5+offset});''')
change(' unsigned sub=junction[i][x]+junction[u][f]+junction[t][v]+junction[y][j];',''' unsigned sub=junction[i][x]+junction[s.p[b-1]][f]+junction[t][s.p[c]]+junction[y][j];
 if(back)x=s.p[c],y=s.p[b-1];''')
change('  double credit=coins[r.next()&4095]*temp;','''  if(back)m.dC+=R*P-L*Q;
  double credit=coins[r.next()&4095]*temp;''')
change('''  int left=w.delta(s,p,w.before(p),no);if(left==w.forbidden)continue;
  int right=w.delta(s,p2,w.before(p2),no);if(right==w.forbidden)continue;''','''  int left=-w.before(m),right=0;
  if(!w.freeAll){
   if(!w.run(a,b-1,h-b+(back?l:0),left,no)||!w.run(b,h-1,a-b,left,no)||
      !w.run(c,d-1,h-c-(back?q:0),left,no)||!w.run(h,c-1,d-c,left,no))continue;
  }''')
change(' Pivot::apply(s,w,ans);',''' if(back){
  auto z=s.p.begin();int h=ans.mid;
  rotate(z+a,z+b,z+h);rotate(z+h,z+c,z+d);
  rotate(z+h-q,z+h,z+h+l);
  auto&m=ans.m;
  s.rebuild(a,d-1);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,ans.diff);
 }else Pivot::apply(s,w,ans);''')

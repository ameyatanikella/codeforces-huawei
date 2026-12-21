static inline bool four(const State&s,RNG&rng,Move&m,int width,int bias){
 uint64_t r=rng.next();
 int x=rng.range(N),y;
 if((r&7)<2&&BADN)x=s.pos[BADA[rng.range(BADN)]];
 int u=s.p[x];
 if((r&24)&&PREFN[u])y=s.pos[PREF[24*u+rng.range(1+rng.range(min(12,PREFN[u])))]&65535];
 else if((r&32)&&recent.count>=4){
  int v=recent.next[u][rng.range(recent.count)];
  if(v<0)return false;
  y=s.pos[v];
 }else y=rng.range(N);
 if(y==x||y==x+1)return false;
 int a=min(x+1,y),c=max(x+1,y);
 int p=1+rng.range(width),q=1+rng.range(width);
 if((r&192)==0)p=coalFwd[s.p[y]],q=coalBwd[u];
 if(((r>>12)&15)<(unsigned)bias)q=p;
 int b,d;
 if(r&512){
  b=a;d=c;
  a-=p;c-=q;
 }else b=a+p,d=c+q;
 if(a<0||b>=c||d>N)return false;
 m.type=2;m.a=a;m.b=b;m.c=d-1;m.j=c;
 // Two crossed pairs of cuts, including the sentinel endpoints.
 auto cross=[&](int i,int j){
  int x=s.at(i-1),y=s.at(j-1),v=s.at(i),w=s.at(j);
  uint32_t l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);
  m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
  m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
 };
 cross(a,c);cross(b,d);
 m.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
 return true;
}
static inline bool fourPrec(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 for(int k=a;k<b;k++)for(int v:succ[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<d)return false;
 for(int k=c;k<d;k++)for(int v:pred[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<c)return false;
 return true;
}
static inline bool fourFeas(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 for(int k=a;k<b;k++)if(k+d-b>hi[s.p[k]])return false;
 for(int k=c;k<d;k++)if(k+a-c<lo[s.p[k]])return false;
 int step=d-c-(b-a);
 if(step)for(int k=b;k<c;k++)if(k+step<lo[s.p[k]]||k+step>hi[s.p[k]])return false;
 return fourPrec(s,m);
}
static void fourApply(State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 int temp[505];auto p=s.p.data();
 copy(p+a,p+b,temp);
 copy(p+c,p+d,temp+(b-a));
 memmove(p+a+(d-c),p+b,(c-b)*sizeof(int));
 copy(temp,temp+(b-a),p+d-(b-a));
 copy(temp+(b-a),temp+(b-a)+(d-c),p+a);
 s.rebuild(a,d-1);
}

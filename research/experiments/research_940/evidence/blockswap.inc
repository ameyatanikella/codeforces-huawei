// Four directed boundary changes: [A][M][B] -> [B][M][A].
// Encode the two interior cut positions in m.b; Move's size is unchanged.
static inline void deltaDistantBlocks(const State&s,Move&m) {
 int a=m.a,b=m.b/N,c=m.b%N,d=m.c+1;
 int pa=s.at(a-1),af=s.p[a],al=s.p[b-1],mf=s.p[b],ml=s.p[c-1],bf=s.p[c],bl=s.p[d-1],nx=s.at(d);
 m.dG=sv(pa,bf)+sv(bl,mf)+sv(ml,af)+sv(al,nx)-sv(pa,af)-sv(al,mf)-sv(ml,bf)-sv(bl,nx);
 m.dE=rv(pa,bf)+rv(bl,mf)+rv(ml,af)+rv(al,nx)-rv(pa,af)-rv(al,mf)-rv(ml,bf)-rv(bl,nx);
 ll oa=s.PO[b]-s.PO[a],om=s.PO[c]-s.PO[b],ob=s.PO[d]-s.PO[c];
 ll wa=s.PP[b]-s.PP[a],wm=s.PP[c]-s.PP[b],wb=s.PP[d]-s.PP[c];
 m.dC=ob*(wm+wa)+om*(wa-wb)-oa*(wb+wm);
}
static inline bool feasibleDistantBlocks(const State&s,const Move&m) {
 int a=m.a,b=m.b/N,c=m.b%N,d=m.c+1;
 int da=d-b,dm=(d-c)-(b-a),db=a-c;
 for(int k=a;k<d;++k) {int v=s.p[k],p=k+(k<b?da:k<c?dm:db);if(p<lo[v]||p>hi[v])return false;}
 for(int k=a;k<b;++k)for(int v:succ[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<d)return false;
 for(int k=b;k<c;++k)for(int v:succ[s.p[k]])if(s.pos[v]>=c&&s.pos[v]<d)return false;
 return true;
}
static inline void applyDistantBlocks(State&s,const Move&m) {
 int a=m.a,b=m.b/N,c=m.b%N,d=m.c+1;
 rotate(s.p.begin()+a,s.p.begin()+b,s.p.begin()+d);
 rotate(s.p.begin()+a,s.p.begin()+a+c-b,s.p.begin()+d-(b-a));
 s.rebuild(a,d-1);
}
static double NEW_BLOCK_RATE=0;

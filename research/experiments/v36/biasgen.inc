static void charge(State&s,long iters,double frac,double temp,RNG&r){
 auto&f=field;
 if(!f.kind||frac<f.begin)return;
 int at=iters%f.period;
 if(f.n&&(at==0||at>=f.period*f.spread||frac>=f.end))f.reset(s,junction);
 if(at||frac>=f.end)return;
 f.rounds++;
 bool used[505]={},in[505]={};
 int j0=clamp(int(temp*f.debt*1e3/s.invQG),1,129000);
 for(int z=0;z<f.count*7&&f.n<f.count;z++){
  int u=na&&r.range(4)?active[r.range(na)]:r.range(N);
  if(used[u]||PREFN[u]==0)continue;
  int kind=f.kind;if(kind==5)kind=1+r.range(4);
  int v=-1;
  if(kind==4)v=s.at(s.pos[u]+1);
  else if(kind==3&&net.n){
   auto v0=net.p[r.range(net.n)];
   for(int j=0;j+1<N;j++)if(v0[j]==u){v=v0[j+1];break;}
  }else if(kind==2&&recent.count)v=recent.next[u][r.range(recent.count)];
  else v=PREF[u*24+r.range(min(PREFN[u],1+r.range(8)))]&65535;
  if(v<0||v==u||in[v]||(kind!=4&&s.pos[u]+1==s.pos[v]))continue;
  int g=sr(u,v)&131071;
  int d=kind==4?-min(g,j0):min(131071-g,j0);if(!d)continue;
  int h=f.n++;f.u[h]=u;f.v[h]=v;f.delta[h]=d;f.adverse|=d<0;
  used[u]=true;in[v]=true;SR[u*N+v]+=d;junction[u][v]+=d;
 }
 f.changed+=f.n;
 s.Gi+=f.extra(s);s.syncGE();
}

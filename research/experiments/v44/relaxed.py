from replay import *
src=r'''
 static Dual44 dual;
 dual.positions();
 double q=1/(Qsum+s.G);
 double plain=dual.arcs(q,0),joint=dual.arcs(q,.5);
 int hits=0;double bad=0,regret=0,charge=0;
 for(int k=0;k<=N;k++){
  int u=k?s.p[k-1]:N,v=k<N?s.p[k]:N;
  hits+=dual.mate[u]==v;
  double cost=dual.link[u][v];
  regret+=cost-dual.mu[u]-dual.nu[v];
  if(v!=N){bad+=dual.pos[v][k];if(u!=N)charge+=cost+q*sv(u,v)-.002*rv(u,v);}
  if(cost>2.)return 7;
 }
 double c=s.cost*INV_B-dual.assign,g=-plain-q*s.G+.002*s.E;
 fprintf(stderr,"gap %d %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f\n",N,init,c*init,g*init,(joint-plain)*init,regret*init,bad*init,(c+g+plain-joint)*init,hits/double(N+1),elapsed()-a);
'''
if __name__=='__main__':build((d/'relaxed.inc').read_text(),'relaxed',src)

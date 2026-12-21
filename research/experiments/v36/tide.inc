static bool intervene(State&s,WindowPenalty&w,RNG&r,double rate,double pressure,double invT,double stop,double period,double part){
 static Band b;
 auto&u=swell;double since=elapsed();
 if(since>=stop-.001){u.next=2;return false;}
 b.width=u.width;b.span=u.span;b.degree=u.choices;b.fee=u.toll;b.chance=u.scatter;
 b.noise=u.phase;b.pen=&w;b.rate=rate;b.penalty=pressure;b.tempInv=invT;b.moved=false;
 auto [l,h]=b.select(s,r);
 b.scan(s,r,l,h,r.range(2),min(since+.004,stop-.0001));
 u.launched++;double cost=elapsed()-since;
 u.spent+=cost;
 u.next=max(part,u.next)+cost*period*(u.end-u.begin)/u.share;
 return b.moved;
}

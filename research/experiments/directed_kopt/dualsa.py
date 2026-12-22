from side import *
doublepass=rebuild(s,[(35105,35106,',step=(.985-q8)/3840;'),(35285,35299,'step'),(43654,43655,'''
Z K reset_sa_state(){
  xl=fo{}; vi=Flow{}; f4=Drift{}; dn=Filter{};
  w1.at=2048; memset(w1.full,0,sizeof(w1.full));
  memset(pf.mem,0,sizeof(pf.mem));
  memset(memo.jz,0,sizeof(memo.jz));
  memset(b9,0,sizeof(b9));
  ql.j7=0; ql.za=0;
}
Z'''),(63832,63833,'''if(N>=80){
  S t_sa=TL*pj, t0=Zp, t_mid=t0+(t_sa-t0)*0.58;
  y6.size=1920; y6.qm=y6.q8; y6.step=(.985-y6.q8)/1920;
  gb(kh,qu,t_mid,.7);
  if(xs){qc dw;qb tmp=kh;c6(tmp,dw,0);}
  qb b2=xf.p.empty()?kh:xf;
  if(!xf.p.empty()){
    L>nx(N,-1);Ye+1<N;k++)nx[xf.p[k]]=xf.p[k+1];
    I best_ov=N+1;
    for(H&[nm,p]:jv){
      if(!q0(p)||zs(p)>B)T
      I ov=0;Ye+1<N;k++)if(nx[p[k]]==p[k+1])++ov;
      if(ov<best_ov){best_ov=ov;b2.x4(p);}
    }
    if(best_ov>N*2/3){
      X st=0;st<N*2;++st){qx m;if(ut(b2,qu,m)&&x7(b2,m)&&b2.qt+m.dC<=B)zz(b2,m);}
    }
  }
  reset_sa_state();
  y6.size=3840; y6.qm=y6.q8; y6.step=(.985-y6.q8)/1920;
  gb(b2,qu,t_sa,.7);
  if(xs){qc dw;qb tmp=b2;c6(tmp,dw,0);}
  kh=xf.p.empty()?kh:xf;
}else{
  g'''),(63885,63886,'\n}i')])
if __name__=='__main__':consider('403042754','double',doublepass,(65314,3039619661,4181679879),sys.stdin.read().strip())

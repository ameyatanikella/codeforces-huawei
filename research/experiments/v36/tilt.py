exec(open('twins0.py').read())
add('static inline double deltaF', 'static double re=2e-6;')
rep('-(double)m.dEi*2e-6;', '-(double)m.dEi*re;')
rep('double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;', 'double rem=room+h.dGi*.001*s.invQG-re*h.dEi-h.dC*price*INV_B;')
rep('dg*scale-dr*2e-6-', 'dg*scale-dr*re-')
rep('if(s.cost+dc>B||dg*.001*s.invQG-de*2e-6-price', 'if(s.cost+dc>B||dg*.001*s.invQG-de*re-price')
rep(' const double factor=1.25,initprice=.58;', ' const double factor=atof(envs("FACTOR","1.25")),initprice=atof(envs("BASE",".58"));')
add(' for(;;iters++){',''' const double ca=atof(envs("AX",".22")),ra=atof(envs("AY",".14")),sweep=atof(envs("CYC","9")),begin=atof(envs("A",".06")),end=atof(envs("Z",".79")),power=atof(envs("POW","1")),phi=atof(envs("PHI","0"));
 const int type=atoi(envs("FORM","0"));
 double height=0,dx=0,dy=0,accx=0,accy=0;
 int seg=-1;
 ''')
rep('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-1.4*frac);', '''    if(mainPass){
     price=1.+initprice*extra*max(0.0,1.0-1.4*frac);re=.000002;
     if(frac>begin&&frac<end){
      double u=(frac-begin)/(end-begin);
      double w=sweep*u,phase=6.283185307179586*w;
      height=pow(1.-u,power);
      if(type==0){
       dx=sin(phase);dy=cos(phase+phi);
      }else if(type==1){
       dx=cos(phase);dy=sin(phase+phi);
      }else if(type==2){
       if((int)w!=seg){seg=(int)w;dx=2.*rng.uni()-1.;dy=2.*rng.uni()-1.;}
      }else if(type==3){
       if((int)w!=seg){
        seg=(int)w;
        dx=BEST.p.empty()?0:clamp((double(s.cost)-BEST.cost)*INV_B*250.,-1.,1.);
        dy=BEST.p.empty()?0:clamp((s.E-BEST.E)*.5,-1.,1.);
       }
      }else if(type==4){
       dx=cos(phase+phi);dy=-dx;
      }else if(type==5){
       dx=dy=1.;
      }
      price=clamp(price+ca*dx*height,.33,4.8);re*=clamp(1.+ra*dy*height,.33,4.);
      accx+=dx*height;accy+=dy*height;
     }
    }''')
rep(' closeWindows();\n offerBest(s);',' re=2e-6;\n closeWindows();\n offerBest(s);')
rep(' BADN=0;\n}', ''' if(mainPass)fprintf(stderr,"TILT %g %g\\n",accx,accy);
 BADN=0;
}''')

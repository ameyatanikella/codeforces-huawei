"""Scarcity from a regularized assignment instead of two local bids."""
from front import change,base,root
import price
def transform(s=base,conf=None):
    opts=dict(temp=.075,amount=.67,lock=.13,alive=.0,cycles=6,rent=.0)
    cfg=[]
    for k,d in opts.items():
        t='int' if type(d)==int else 'double'
        if conf is None:
            cfg.append('  const '+t+' h_'+k+'='+('atoi' if t=='int' else 'atof')+'(envs("H_'+k.upper()+'","'+str(d)+'"));')
        else:cfg.append('  static constexpr '+t+' h_'+k+'='+str(conf.get(k,d))+';')
    s=price.transform(s,*([None]*3 if conf is None else [conf.get('live',.42),conf.get('anchor',.6),conf.get('step',.19)]))
    return change(s,'    makeCandidates();','\n'.join(cfg)+'''
    // A soft one-to-one assignment accounts for competition at both
    // endpoints. The ridge leaves capacity for the two ends of a path.
    const double unit=.001+38*min(.01,s.invQG),eps=unit*h_temp;
    static double z[505][505];
    double a[505],b[505];
    fill_n(b,N,1.);
    for(int i=0;i<N;i++)for(int j=0;j<N;j++){
     bool keep=s.at(s.pos[i]+1)==j;
     if(keep)weight[i][j]-=h_alive*unit;
     double v=(weight[i][j]-res[i]-bid[j])/eps;
     z[i][j]=v< -14?0:exp(min(10.,v));
    }
    for(int r=0;r<h_cycles;r++){
     double c[505];
     fill_n(c,N,h_lock);
     for(int i=0;i<N;i++){
      double d=h_lock;
      for(int j=0;j<N;j++)d+=z[i][j]*b[j];
      a[i]=1/d;
      for(int j=0;j<N;j++)c[j]+=z[i][j]*a[i];
     }
     for(int j=0;j<N;j++)b[j]=1/c[j];
    }
    for(int i=0;i<N;i++){
     res[i]-=h_amount*eps*log(a[i]);
     bid[i]-=h_amount*eps*log(b[i]);
    }
    rent=h_rent+.05;
    makeCandidates();''')
if __name__=='__main__':(root/'bin/v43_study/entropy.cpp').write_text(transform())

exec(open("adjusted.py").read())
add('static bool chainStep', '''static double sCut=atof(envs("SCUT",".5")),sCont=atof(envs("SCONT","0")),sMax=atof(envs("SMAX",".70")),sLift=atof(envs("SLIFT",".9")),sDead=atof(envs("SDEAD",".6"));
static double sRate=atof(envs("RATE","0")),sPay=atof(envs("PAY","0")),sExtra=atof(envs("EXTRAC","0"));
''')
rep('weightR=.9;limitR=.5;pruneR=.7;', 'weightR=sLift;limitR=sCut;pruneR=sMax;')
rep('caution=.6;timeoutR=17;', 'caution=sDead;timeoutR=17;')
rep('double best=depth?-extension:0.,remain=0;', 'double best=depth?-extension-sCont*scal:0.,remain=0;')
rep('double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});','''double q0=weak(xi,yj),q1=weak(xj,yk),q2=weak(xk,yi);
    double opt=max({q0,q1,q2});
    double value=weightR*opt-sRate*(q0+q1+q2)-sPay*(h.dC*price*INV_B)-sExtra*scal*((D-L)*(1./N));''')
rep('gain+=min(ceiling,weightR*opt);','gain+=min(ceiling,value);')

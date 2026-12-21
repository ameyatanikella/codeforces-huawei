from build import *
s=s.replace(' if(heat>.5&&N>=50)edgePrices',' int arm=atoi(envs("MODE","0"));\n if(heat>.5&&N>=50)edgePrices')
s=s.replace('factor=2.09,initprice=0.71,pEnd=0.747','factor=arm==3?1.05:arm==8?1.3:2.09,initprice=arm==9?0.:0.71,pEnd=arm==2?.38:0.747')
s=s.replace('oldP=4;GAP=6','oldP=arm==1?0:4;GAP=6')
s=s.replace('nextK=30;stepK=5;origin=.34;', '''nextK=30;stepK=5;origin=.34;
 if(arm==5){layers=12;recovery=2.6;nextK=54;stepK=7;origin=.15;weightR=.99;pruneR=1.1;}
 if(arm==7){nextK=60;stepK=10;}
''')
s=s.replace('if(soft&&frac>=archStart','if(arm!=6&&soft&&frac>=archStart').replace('if(soft&&dual.mode','if(arm!=6&&soft&&dual.mode')
s=s.replace('if(m.type||fraction<pivot)return;', 'if(arm==4||m.type||fraction<pivot)return;')
s=s.replace('fade=0.05;', 'fade=arm==8?.145:0.05;')
(b/'isolate.cpp').write_text(s)

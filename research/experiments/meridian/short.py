from crossing import *
def short(z):
 z=crossing(z)
 z=replace(z,'static int debt,capD;', 'static int debt,capD,distD;')
 z=replace(z, 'for(int v:out[u])change+=unsigned(s.pos[v]-x)<unsigned(y-x);','''for(int v:out[u])if(unsigned(s.pos[v]-x)<unsigned(y-x)){
    if(c-a-abs(s.pos[v]-k)>distD)return 100;
    change++;
   }''')
 z=replace(z,'if(!debt||net.n)net.save(s,frac);\n    else if(frac>=net.next)net.next=frac+.001;', 'net.save(s,frac);')
 z=replace(z,'if(!win.total&&!debt)return;debt=0;capD=0;', 'if(!win.total&&!debt)return;\n  debt=0;capD=0;')
 z=replace(z,'if(soft&&arcs){','if(soft&&arcs){\n    distD=modeD&2?32:6;')
 z=replace(z,'double stopD=modeD&4?.94:.79;', 'double stopD=modeD&4?.63:.85;')
 z=replace(z,'capD=frac<stopD?(modeD&2?5:2):0;', 'capD=frac<stopD?1:0;')
 z=replace(z,'(3.7/invT+.082*scal)*controlD','(5.4/invT+.135*scal)*controlD')
 z=replace(z,'double controlD=(modeD&1?feedback:1.);', 'double controlD=(modeD&1?feedback:1.);')
 z=replace(z,'if(soft&&frac>=adjustAt){','''if(soft&&debt&&frac>.89&&!(iters&16383)){
    auto p=repairToward(s.p);
    if(validOrder(p)&&fullCost(p)<=B){s.init(p);win.total=0;debt=0;win.init(s);offerBest(s);}
   }
   if(soft&&frac>=adjustAt){''')
 return z
if __name__=='__main__':
 z=short(kagu())
 if len(sys.argv)>1:many({'shortD':z,'shortAud':audit(z)})
 else:print(len(z))

"""Charge the first disallowed position differently from additional
displacement. The walk crosses pinned positions with an exact soft bill."""
from surge import *
import re
def elastic(z=None):
 z=z or surge()
 z=one(z,'struct WindowPenalty{','''struct Elastic{
 int reach=8,cap=8,mode=0,every=65536;
 double feasible=.01062,floor=.04;
 inline int price(int v)const{return min(v,cap);}
} elastic;
struct WindowPenalty{''')
 i=z.index('struct WindowPenalty{')
 j=z.index('struct Traces{')
 q=z[i:j].replace('>8','>elastic.reach').replace('>short(8)','>short(elastic.reach)')
 q=one(q,'D[k]=weight[k]*distance(v,k);','D[k]=weight[k]*elastic.price(distance(v,k));')
 q=one(q,'   sum+=d*load(weight+i);','''   d=d>short(elastic.cap)?short(elastic.cap):d;
   sum+=d*load(weight+i);''')
 q=one(q,'   return weight[a]*u+weight[c]*v-D[a]-D[c];','   return weight[a]*elastic.price(u)+weight[c]*elastic.price(v)-D[a]-D[c];')
 q=re.sub(r'(diff\+=weight\[.*?\]\*)(max\(0,.*?\)\));',r'\1elastic.price(\2);',q)
 assert q.count(']*elastic.price')==9
 q=one(q,'   w=clamp(w+(D[k]?2:-1),4,20);','''   int v=s.p[k];
   int minimum=4;
   if(elastic.mode&1)minimum=hi[v]-lo[v]<8?2:5;
   if(elastic.mode&2)minimum=hi[v]-lo[v]<8?8:4;
   w=clamp(w+(D[k]?((elastic.mode&4)?5:2):-1),minimum,(elastic.mode&8)?10:20);''')
 z=z[:i]+q+z[j:]
 z=one(z,'  w.D[k]=b*max(0,max(l,h));','  w.D[k]=b*elastic.price(max(0,max(l,h)));')
 z=one(z,'  if(d>8)return false;\n  delta+=d*w.multiplier[x];','  if(d>elastic.reach)return false;\n  delta+=elastic.price(d)*w.multiplier[x];')
 z=one(z,'if(!w.freeAll&&((w.HIK[L]+D-C>8)|(w.LOK[C]+C-L>8)))','if(!w.freeAll&&((w.HIK[L]+D-C>elastic.reach)|(w.LOK[C]+C-L>elastic.reach)))')
 z=one(z,'  fill_n(win.multiplier,N,4);','''  elastic.reach=clamp(atoi(envs("REACH","8")),1,24);
  elastic.cap=clamp(atoi(envs("CAP","8")),1,elastic.reach);
  elastic.mode=atoi(envs("MODE","0"));
  elastic.feasible=atof(envs("TARGET",".01062"));
  elastic.floor=atof(envs("FLOOR",".04"));
  elastic.every=atoi(envs("INTERVAL","65536"));
  fill_n(win.multiplier,N,4);''')
 z=one(z,'control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0','control*exp(.10*(elastic.feasible-feasibleSamples/32.0)),elastic.floor,4.0')
 z=one(z,'if(!win.freeAll&&(iters&65535)==0)win.adjust(s);','if(!win.freeAll&&(iters&(elastic.every-1))==0)win.adjust(s);')
 z=one(z,'win.weight[m.a]*win.distance(z0,m.a+m.c+1-m.b)','win.weight[m.a]*elastic.price(win.distance(z0,m.a+m.c+1-m.b))')
 z=one(z,'win.weight[m.b]*win.distance(z1,m.a);','win.weight[m.b]*elastic.price(win.distance(z1,m.a));')
 return z
if __name__=='__main__':build('elastic',trial(elastic()))

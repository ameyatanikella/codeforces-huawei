from boundary import *
def shoal(z):
 z=z.replace('static bool retried;', (d/'shoal.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' shoal.init();\n const double curve=0.11,')
 z=z.replace('fraction=frac;','fraction=frac;shoal.phase=frac;')
 z=z.replace(' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];',' if(g>0)shoal.put(s,w,room,pressure,low,depth);\n Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];')
 z=z.replace('  copy_n(s.p.data(),N,p[n++]);','''  if(shoal.mode&16384){
   if(shoal.save(p[n],n)&&n<M-2)++n,++shoal.copied;
   copy_n(s.p.data(),N,p[n++]);
  }else{
   if(!shoal.save(p[n],n))copy_n(s.p.data(),N,p[n]);++n;
  }''')
 z=z.replace('  next+=(.985-start)/size;', '  next+=(.985-start)/size*(shoal.mode&16384?2.:1.);')
 z=z.replace('purse.reset();mirror(s,win,shortlist);','purse.reset();shoal.flip();mirror(s,win,shortlist);')
 z=z.replace(' const vector<int>&out=', ' shoal.show();\n const vector<int>&out=')
 assert 'shoal.put' in z and 'shoal.save' in z and 'shoal.phase' in z
 return z
if __name__=='__main__':(b/'shoal.cpp').write_text(shoal(seal(peregrine())))

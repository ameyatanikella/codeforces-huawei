"""Damped logistic fit with monotone backtracking for the training loss."""
from common import *
import calendarfit,inspect
def repaired():
 code=(k/'calendartrain.cpp').read_text()
 step='  for(int j=0;j<K;j++)w[j]+=step[j];'
 assert code.count(step)==1
 return code.replace('w[0]=-2.1;w[17]=.60;','w[0]=.1;w[17]=1.;').replace(step,'''  for(double scale=1.;scale>1.e-6;scale*=.5){
   V candidate=w;
   for(int j=0;j<K;j++)candidate[j]+=step[j]*scale;
   double test=0;
   for(auto&t:bank){
    double z=t.dot(candidate);
    test+=(softplus(z)-z*t.y)*t.weight;
   }
   for(int j=0;j<K;j++)test+=.5*(j?.8:.001)*candidate[j]*candidate[j];
   if(test<L){w=candidate;break;}
  }''')
def run2():
 write('dampedcalendar',repaired())
 src=inspect.getsource(calendarfit).replace('calendartrain','dampedcalendar').replace('calendar_coef.txt','better_coef.txt').replace('calendar_test.csv','better_test.csv')
 scope={'__name__':'local'}
 exec(src,scope)
 scope['fit']()
if __name__=='__main__':run2()

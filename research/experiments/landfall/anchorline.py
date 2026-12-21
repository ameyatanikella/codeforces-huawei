from build import *
# The reference prefix is an exact restart for a move beginning at
# this cut. Memoize just its label, including its route predecessor.
s=replace(base,'  x[0]={prefix(m),prefix(m),0,m,0,0};','''  x[0]={prefix(m),prefix(m),0,m,0,0};
  Line ref=x[0];int slot=0;''')
s=replace(s,'   n=0;\n   for(int a=0;a<num&&n<width;a++){','''   ref.rem.del(k);ref.due.del(job[k].deadline);ref.tm+=job[k].len;ref.last=k;ref.hash^=key[k];
   int found=-1;
   n=0;
   for(int a=0;a<num&&n<width;a++){''')
s=replace(s,'    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;\n   }','''    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
    if(i==k&&t.rem.a==ref.rem.a&&t.rem.b==ref.rem.b&&t.value>=0.)found=j;
   }
   // Keep an exact incumbent prefix even when no descendant survived.
   // If a superior label reaches the same set and tail, use that.
   if(found<0){
    y[n]=ref;route[k][n]={(short)slot,(short)k};found=n++;
   }
   slot=found;ref=y[slot];''')
save('buoy',s)
# Draw links proposed by both directions of the same segment.
t=replace(base,' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){')
t=replace(t,'   scan(s,rng,l,l+a,rng.range(2),stop);','''   bool rev=rng.range(2);double f=s.F();
   scan(s,rng,l,l+a,rev,stop);
   if(s.F()>f&&elapsed()<stop)scan(s,rng,l,l+a,!rev,stop);''')
save('backwash',t)

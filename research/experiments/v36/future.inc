   if(num>width&&k+1<m){
    int q=min(num,int(width*recheck));
    if(q<num)nth_element(pool,pool+q,pool+num);
    num=q;
    int at=k+1;
    for(int h=0;h<num;h++){
     Ed&c=pool[h];auto&t=x[c.src];int i=c.job;
     Mask a=t.rem;a.del(i);int base=a.first();
     double same=(a.has(i+1)?1:0);
     double breakFee=unit*(shape0*min(5,at-base)+hold*min(5,(a&prefix(at)).count())+keep*same+preserve*(i==t.last+1)-drag*min(70,abs(at-i-1)));
     double first=clamp(value[i][base],-unit*1.8,unit);
     double v=0;
     if(modeF==1){
      auto m=okslot[at]&a;
      v=unit*((m&bestQ[i])?.025:(m&goodQ[i])?-.13:(m&fairQ[i])?-.32:(m&weakQ[i])?-.58:-.85);
     }else if(modeF==2){
      if(!(same&&okslot[at].has(i+1))){
       v=-unit;
       auto m=okslot[at]&a;
       if(m.has(base)&&!(job[base].pred&a))v=max(v,first);
       Mask z=m&job[i].pref;
       for(int g=0;g<3&&z;g++){
        int a0=z.pop();
        if(!(job[a0].pred&a))v=max(v,value[i][a0]-extraQ[at][a0]);
       }
      }
     }else if(modeF==3){
      v=-unit;
      Mask m=okslot[at]&a;
      Mask next={m.a&~(a.a<<1),m.b&~((a.b<<1)|(a.a>>63))};
      Mask z=(job[i].pref&m)|next;
      if(m.has(i+1))z.mark(i+1);
      while(z){
       int a0=z.pop();
       if(!(job[a0].pred&a))v=max(v,value[i][a0]-extraQ[at][a0]);
      }
     }else if(modeF==4){
      auto m=okslot[at]&a;
      if(same&&m.has(i+1))v=0;
      else{
       v=unit*((m&bestQ[i])?0.:(m&goodQ[i])?-.15:(m&fairQ[i])?-.33:(m&weakQ[i])?-.55:-.9);
       if(m.has(base))v=max(v,first);
      }
     }
     c.f+=scaleF*(breakFee+closeF*first+lookF*v);
    }
   }

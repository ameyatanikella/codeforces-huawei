    int x0=base;
    if(entry==0)choices=choices&(fixed|heads);
    else if(entry==2)choices=(choices&(fixed|heads|seats[at]))|heads;
    else if(entry==3)choices=choices&(fixed|heads|heads.next());
    else if(entry==4)choices=a;
    if(expires==at&&(entry||fixed.has(w)||heads.has(w)))choices={},choices.mark(w);
    Mask ends=a.without(a.prev());ll dx=0,dy=0;
    int head=base,tail0=ends.pop();
    heads.del(head);
    while(choices){
     int i=choices.pop();auto&z=job[i];
     if(z.early>at||z.late<at||(z.pred&a))continue;
     while(i>tail0){
      dx+=pp[tail0+1]-pp[head];dy+=po[tail0+1]-po[head];
      head=heads.pop();tail0=ends.pop();
     }
     int want=min(endOf[i],tail0+1);
     int e0=reach(t,a,i,want,at,expires);
     if(!tease&&e0!=want)continue;
     if(e0==i)continue;
     int last=cuts?i+1:e0;
     for(int e=e0;e>=last;e--){
      if(e<e0&&cuts==1&&e!=alt[i])continue;
      if(e<e0&&cuts==2&&e!=i+1)continue;
      if(e<e0&&cuts==3&&e!=i+1&&e!=alt[i]&&e!=e0-1)continue;
      int g=gaps+int(i!=head)+int(e<=tail0)-1;
      if(g>cap)continue;
      checked++;
      ll C=(dx+pp[i]-pp[head])*(po[e]-po[i])-(dy+po[i]-po[head])*(pp[e]-pp[i]);
      double d=t.value+value[v][i]-C*inv;
      int tm=at+e-i;
      if(i==x0&&(e==tm||(e==tail0+1&&(!heads?m:heads.first())==tm))){
       double cost=d+value[e-1][tm];joined++;
       if(cost>high)high=cost,best=k,owner=j,id0=i,end0=e;
      }
      if(tm==m)continue;
      unsigned h=t.hash^bits[i]^bits[e];
      int b=(h+key[e-1]*13585u)>>16;
      int f=job[v].last,h0=z.from;
      double pref=net.bySlot[rev?r-1-at:l+at][h0]+(rev?net.byArc[h0][f]:net.byArc[f][h0]);
      double fit=d-ev*g+noise0[rng.next()&4095]+pref
          -opening*((!fixed.has(i)&&i!=head)+(e<want))+lean*(tm-k-1)
          +nearby*(e-i-1);
      if(fit<floor&&n>width/2&&h!=0)continue;
      int idx;
      if(tab[b]==generation&&pool[loc[b]].code==h&&pool[loc[b]].groups==e){
       idx=loc[b];
       if(d<=pool[idx].raw)continue;
       counts[cutbin[idx]]--;
      }else tab[b]=generation,loc[b]=idx=num++;
      int bin=clamp(84+int(clamp((fit-low)*bins,-300.,300.)),0,255);
      counts[bin]++;cutbin[idx]=bin;
      pool[idx]={d,fit,h,j,(short)i,(short)e};
     }
    }
   }

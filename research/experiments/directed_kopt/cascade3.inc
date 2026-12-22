  int scan=plan&64?8:plan&2048?3:5;
  auto request=[&](int g,int base){
   trySlot(base,base);
   if(plan&8192)return;
   int bound=plan&4096?3:1;
   int h0=plan&16384?1+r->range(6):1;
   for(int h=h0;h<h0+bound;h++){
    trySlot(g+h,g);trySlot(g-len-h,g-len);
   }
  };
  for(int j=0;j<min(scan,PREFN[u]);j++){
   int g=s->pos[PREF[u*24+j]&65535];request(g,g-len);
  }
  for(int j=0;j<min(scan,nr[v]);j++){
   int g=s->pos[invQ[v][j]]+1;request(g,g);
  }
  if(plan&4)for(int h=len+1;h<=len+3;h++)trySlot(a-h,a-h),trySlot(a+h,a+h);
  if(plan&512)for(int y=0;y<min(5,recent.count);y++){
   int l=recent.next[u][y];if(l>=0)request(s->pos[l],s->pos[l]-len);
  }
  for(int i=0;i<n&&remaining>0;i++){
   dest[size]=top[i].dst;
   order[size++]=top[i].k;
   if(explore(top[i].delta))return true;
   --size;
  }

 // A new prefix of duration t leaves a deadline feasibility problem.
 // Place the remaining jobs by earliest latest-completion as a relaxation.
 // Forcing i first inserts its duration ahead of all earlier deadlines.
 int look=atoi(envs("DUECOUNT","7")),expose=atoi(envs("DUEADD","0")),tighten=atoi(envs("TIGHTEN","1"));
 void orderDeadlines(){
  if(tighten){
   for(int i=units-1;i>=0;i--){
    Mask p=job[i].pred;
    while(p){int j=p.pop();job[j].late=min(job[j].late,job[i].late-job[j].len);}
   }
   for(int i=0;i<units;i++){
    Mask p=job[i].pred;
    while(p){int j=p.pop();job[i].early=max(job[i].early,job[j].early+job[j].len);}
   }
  }
  if(look)sort(dueOrder,dueOrder+units,[&](int i,int j){
   return job[i].late+job[i].len<job[j].late+job[j].len;
  });
  for(int k=0;k<units;k++)job[dueOrder[k]].deadline=k;
 }
 int demand(Mask left,int t,Mask &free) const{
  int budget=505;
  for(int q=0;q<look&&left;q++){
   int i=dueOrder[left.pop()];
   if(job[i].len<=budget)free.mark(i);
   int slack=job[i].late-t;
   if(slack<0)return -1;
   budget=min(budget,slack);
   t+=job[i].len;
  }
  return budget;
 }

#include "common.inc"
#include "union.inc"
int main(int argc,char**argv){
 readAll();
 vector<V>pop;
 double average=0;
 for(int k=1;k<argc;k++){
  FILE*f=fopen(argv[k],"r");
  V p(n);for(int &v:p){if(fscanf(f,"%d",&v)!=1)abort();--v;}
  fclose(f);assert(objective(p)>-1e10);
  average+=points(objective(p));
  if(find(pop.begin(),pop.end(),p)==pop.end())pop.push_back(p);
 }
 average/=argc-1;
 for(int cnt:{2,4,8,16,32}){
  int size=min(int(pop.size()),cnt);
  record=-1e12;
  for(int k=0;k<size;k++)offer(pop[k]);
  double b=points(record);
  fprintf(stderr,"%d %.9f %.9f",cnt,b-average,b);
  for(int style=0;style<2;style++){
   Join j;
   for(int h=0;h<size;h++)for(int i=0;i<h;i++)j.combine(pop[h],pop[i],8,style);
   fprintf(stderr," %.9f %d %d",points(record)-b,j.tries,j.works);
  }
  fprintf(stderr,"\n");
 }
 finish();
}

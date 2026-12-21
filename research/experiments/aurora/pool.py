import os
os.environ['CHOICE']='current'
exec((Path(__file__).parent/'current_release.py').read_text())
inject('static void updateCoalitions(','''
static int poolU[8200],poolV[8200],poolN,poolChance,poolLimit;
static void refreshPool(const State&s){
 poolN=0;
 for(int i=0;i<N;i++){
  int u=s.p[i],n=0;
  for(int j=0;j<recent.count;j++){
   int v=recent.next[u][(recent.slot-1-j)&15];
   if(v<0||v==s.at(i+1))continue;
   poolU[poolN]=u;poolV[poolN++]=v;
   if(++n>=poolLimit)break;
  }
 }
}''')
change('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){
     updateCoalitions(s,rng);refreshPool(s);
    }''')
change('  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;','''  if(poolN&&int(r>>25&15)<poolChance){
   int id=(int(r>>11&65535)*poolN)>>16;
   u=poolU[id];v=poolV[id];x=s.pos[u];
  }else v=recent.next[u][((r>>56)*recent.count)>>8];
  if(v<0)return false;''')
change('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;','''  if(poolN&&int(a>>25&15)<poolChance){
   int id=(int(a>>11&65535)*poolN)>>16;
   u=poolU[id];v=poolV[id];i=s.pos[u]+1;
  }else v=recent.next[u][(a>>56)*recent.count>>8];
  if(v<0)return false;''')
change('rare=13;activeP=4;oldP=4;GAP=6;coalP=5;', '''rare=13;activeP=4;oldP=atoi(envs("POLD","3"));GAP=6;coalP=5;
 poolChance=atoi(envs("POOL","8"));poolLimit=atoi(envs("COUNT","3"));''')

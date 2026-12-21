from aim import *
def rhythm(z,m=None):
 # Replace the shared branch threshold by two probabilities.
 # The measured turnover refers to new successor identities.
 if m is None:
  z=z.replace(' const double curve=0.11,',' int policy=atoi(envs("MODE","0"));\n const double curve=0.11,')
 else:z=z.replace(' const double curve=0.11,',f' constexpr int policy={m};\n const double curve=0.11,')
 z=z.replace('static int oldP=2,','static int fanP=2,oldP=2,')
 z=z.replace('int(a>>46&7)<oldP','int(a>>46&7)<fanP')
 z=z.replace('   if(soft&&frac>=reflect','''   if(!(iters&8191)){
    int p=int(.5+8*clamp(.55-.61*flow.turn,.09,.7));
    int q=int(.5+8*clamp(.54-1.8*flow.nov,.1,.66));
    switch(policy){
     case 0:oldP=fanP=2;break;
     case 1:oldP=fanP=p;break;
     case 2:oldP=5;fanP=1;break;
     case 3:oldP=4;fanP=0;break;
     case 4:oldP=fanP=q;break;
     case 5:oldP=p+1;fanP=p-1;break;
     case 6:oldP=p+2;fanP=max(0,p-2);break;
     case 7:oldP=q+1;fanP=q-1;break;
     case 8:oldP=q+2;fanP=max(0,q-2);break;
     case 9:oldP=5;fanP=p-1;break;
     case 10:oldP=4;fanP=1;break;
     case 11:oldP=6;fanP=1;break;
     case 12:oldP=p+2;fanP=1;break;
     case 13:oldP=fanP=4;break;
     case 14:oldP=1;fanP=5;break;
    }
   }
   if(soft&&frac>=reflect''')
 assert 'int(a>>46&7)<fanP' in z and 'int fanP=2,' in z and 'switch(policy)' in z
 return z
if __name__=='__main__':
 (b/'rhythm.cpp').write_text(rhythm(direct(linnet(),20)))
 (b/'rhythmH.cpp').write_text(rhythm(direct(clean_h(),48)))

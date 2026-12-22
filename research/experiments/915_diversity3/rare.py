from build import *
s=(d/'crowd.cpp').read_text()
policy='slot=same*10>=N*9?close:worst;if(qualityNow<quality[slot])return;'
def rare(price,power):
 return s.replace(policy,'''if(same==N-1)return;
   int gain=0,loss[16]{};
   for(int k=0;k<N;k++){
    int a=s.p[k],b=s.at(k+1),n=0;
    for(int j=0;j<16;j++){
     int v=next[a][j];n+=b==v;
     if(v>=0&&b!=v)loss[j]+=options[a][j]==14+(int)(false); 
    }
    gain+=b>=0&&!n;
   }
   double best=0;slot=-1;
   for(int j=0;j<16;j++){
    double z=qualityNow-quality[j]+PRICE*(gain-loss[j])+POWER*(hit[j]-same);
    if(j!=close&&same*100>97*N)continue;
    if(z>best)best=z,slot=j;
   }
   if(slot<0)return;'''.replace('PRICE',str(price)).replace('POWER',str(power)).replace('==14+(int)(false)','==15'))
def unique():
 return s.replace('if(next[i][k]>=0&&next[i][k]!=next[i][j])pool[i][j][n++]=k;', '''if(next[i][k]>=0&&next[i][k]!=next[i][j]){
    int l=0;while(l<n&&next[i][pool[i][j][l]]!=next[i][k])l++;
    if(l==n)pool[i][j][n++]=k;
   }''')
v={'reserve':rare(.000025,.000001),'rarity':rare(.000009,.00001),'unique':unique(),'sparse':rare(.000045,0)}
compile_cases(v,sys.argv[1:])

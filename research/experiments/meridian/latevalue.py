from build import *
def lfit():
 z=(D/'fit.cpp').read_text()
 z=replace(z,'double ridge=z.size()*.00042;', 'double ridge=z.size()*.015;')
 z=replace(z,'for(int t=0;t<8;t++)','for(int t=0;t<2;t++)')
 z=replace(z,'double p=1./(1.+exp(-clamp(s,-16.,16.)));','double p=s;')
 z=replace(z,'double y=r[36];','double y=r[36];')
 z=replace(z,'h=w*p*(1.-p);','h=w;')
 z=section(z,'   assert(r[36]==0', '   (i%5==0?test:train)', '''   if(r[0]<.54||r[3]!=0)continue;
   int mode=stoi(argv[3]);
   r[36]=clamp(r[39],-.6f,.6f);
   if(mode&1)r[36]+=.30f*clamp(r[4]-r[18],-.28f,.28f);
   if(mode&2)r[36]+=.035f*(r[39]>.002);
   if(mode&4)r[36]=clamp(r[36],-.125f,.125f);
   r[30]=clamp(r[4]+r[11],-.25f,.25f);
   r[31]=min(.3f,r[8]);r[32]=max(0.f,r[16]);
   r[33]=min(.55f,r[11]);r[34]=min(0.f,r[4]);
''')
 z=section(z,' vector<vector<int>> sets',' for(int t=1;t>=0;t--){',''' vector<vector<int>> sets{
 {0,1,4,5,6,8,11,12,15,16,17,22,23,27},
 {0,1,4,5,6,7,8,9,10,11,12,15,16,17,20,21,22,23,27,28,30,31,32,33,34,35},
 {0,1,4,5,6,8,11,12,15,16,17,22,23,27,30,31,32,33,34}};
''')
 z=replace(z,'for(int t=1;t>=0;t--){','for(int t=0;t>=0;t--){')
 z=replace(z,'Fit b;b.eval(test[t],true);','')
 z=replace(z,'printf("set %d %d %d ",t,q,k);a.eval(test[t]);','')
 z=replace(z,'min(1.,2./(hi+1e-10))','1.')
 return z
if __name__=='__main__':
 compile_one('latevalue',lfit())
 def study(goal):
  with (D/('value%d.txt'%goal)).open('w') as f:sp.run([B/'latevalue',B/'branchsample','65',str(goal)],stdout=f,check=True)
 with concurrent.futures.ThreadPoolExecutor(3)as pool:list(pool.map(study,range(8)))

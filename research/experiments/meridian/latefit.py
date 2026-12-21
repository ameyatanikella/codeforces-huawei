from build import *
def generate():
 z=(D/'fit.cpp').read_text()
 z=replace(z,'   (i%5==0?test:train)', '''   if(r[0]<.54)continue;
   r[30]=clamp(r[4]+r[11],-.25f,.25f);
   r[31]=r[4]/max(.015f,r[1]);
   // Child scores are measured against the intermediate route.
   // Compare terminal outcomes against the unmodified start only at the root.
   int goal=stoi(argv[3]);
   if(goal==1)r[36]*=r[39]>.002;
   if(goal==2)r[36]*=r[39]>.05;
   if(goal==3)r[36]*=r[39]>-.018;
   (i%5==0?test:train)''')
 z=section(z,' vector<vector<int>> sets',' for(int t=1;t>=0;t--){',''' vector<vector<int>> sets{{0,1,2,13},
 {0,1,2,4,5,6,8,11,12,15,16,17,22,23,27},
 {0,1,2,4,5,6,7,8,9,10,11,12,15,16,17,20,21,22,23,27,28,30,31,35},
 {0,1,2,4,5,6,11,12,15,16,17,27}};
''')
 z=replace(z,'for(int t=1;t>=0;t--){', 'for(int t=0;t>=0;t--){')
 return z
if __name__=='__main__':
 compile_one('latefit',generate())
 def study(goal):
  with (D/('late%d.txt'%goal)).open('w') as f:sp.run([B/'latefit',B/'branchsample','65',str(goal)],stdout=f,check=True)
 with concurrent.futures.ThreadPoolExecutor(3)as pool:list(pool.map(study,range(4)))

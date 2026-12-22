s=open('bk.cpp').read()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('struct Guide{\n','''static bool UN[505][505],useU=false;
static void readU(){const char*f=getenv("UN");if(!f)return;useU=true;ifstream in(f);string l;while(getline(in,l)){stringstream z(l);int p=-1,x;while(z>>x){x--;if(p>=0)UN[p][x]=true;p=x;}}}
struct Guide{
''')
R('for(int j=0;j<N;j++)x[j]=c*float(sv(i,j))+d*float(rv(i,j))-b;','for(int j=0;j<N;j++)x[j]=c*float(sv(i,j))+d*float(rv(i,j))-b-(useU&&!UN[i][j]?UP:0);')
R('L2[j][i]=L1[i][j]=c*float(sv(i,j))+d*float(rv(i,j))-float(G.beta);','L2[j][i]=L1[i][j]=c*float(sv(i,j))+d*float(rv(i,j))-float(G.beta)-(useU&&!UN[i][j]?UP:0);')
R('static bool UN[505]','static float UP=getenv("UP")?atof(getenv("UP")):12;\nstatic bool UN[505]')
R('gd.start(1/(Qsum+88.*(N-1)));if','readU();gd.start(1/(Qsum+88.*(N-1)));if')
open('un.cpp','w').write(s)

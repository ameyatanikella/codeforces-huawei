exec((d/'sync.py').read_text())
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;\n vector<int>edf=')]
s=s.replace('int main(){','int main(int argc,char**argv){')
s+='''
 int orig=0,revised=0,timed=0,top=0;
 double mae=0;
 vector<int>p(N);auto f=fopen(argv[1],"r");
 for(auto &v:p){if(fscanf(f,"%d",&v)!=1)abort();v--;}
 for(int k=0;k+1<N;k++){
  int u=p[k],v=p[k+1];auto row=preferred[u];
  mae+=abs(k-timetable.pos[u]);
  auto rank=[&](int v){return find(row.begin(),row.end(),v)-row.begin();};
  orig+=rank(v)<5;
  sort(row.begin(),row.end(),[&](int a,int b){return timetable.hint[u][a]>timetable.hint[u][b];});
  timed+=rank(v)<5;top+=rank(v)==0;
  auto score=[&](int a){return (weight[u][a]-alpha*bid[a])/timetable.scale+timetable.hint[u][a];};
  sort(row.begin(),row.end(),[&](int a,int b){return score(a)>score(b);});
  revised+=rank(v)<5;
 }
 printf("%d %d %d %d %d %.4f\\n",N-1,orig,timed,revised,top,mae);
}
'''

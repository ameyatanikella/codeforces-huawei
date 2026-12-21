exec(open("volume.py").read())
add('static void edgePrices(double t)', inc('caps'))
rep('int main(){','int main(int argc, char **argv){')
s=s[:s.index(' double maxRowS=0;')]+''' FILE *f=fopen(argv[1],"r");
 vector<int> ans(N);
 for(int &x:ans){if(fscanf(f,"%d",&x)!=1)abort();--x;}
 fclose(f);if(!validOrder(ans))abort();
 State r;r.init(ans);capStudy.go(r,volume);
}
'''

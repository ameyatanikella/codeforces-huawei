exec(open("adjusted.py").read())
add("static bool chainStep",inc('posterior'))
add('int main(){', '#define main diagnostic_main\n#include "epochread.cpp"\n#undef main\n'+inc('teachposterior'))
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+''' prepareIncoming();
 string a=string(argv[1])+"_thermalpath",b=a+":ROUTE_RNG=93871";
 FILE*target=fopen(argv[2],"wb");if(!target)abort();
 inspect(a,b,target,0,5);inspect(b,a,target,1,5);
 fclose(target);
}
'''

exec(open('blue2.py').read())
add('int main(){',inc('fieldstudy'))
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;',s.index('int main(int argc'))]+''' return evaluateStops(argv+1);
}
'''

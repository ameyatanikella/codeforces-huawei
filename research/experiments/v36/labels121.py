exec(open('blue2.py').read())
add('int main(){',inc('sequence121')+inc('labels121'))
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;',s.index('int main(int argc'))]+''' return sequenceData(argv+1);
}
'''

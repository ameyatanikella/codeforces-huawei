exec(open("intervals.py").read())
add('int main(){',inc('movement_audit'))
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' double maxRowS=0;',s.index('int main(int argc'))]+' return measureMotion(argv+1);\n}\n'

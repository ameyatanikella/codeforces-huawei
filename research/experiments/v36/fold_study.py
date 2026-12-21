exec(open("foldback.py").read())
lab=inc("movement_audit")
fixed=lab[:lab.index("struct Contrast")]+"""
static Folding machine;
static bool firstExample=true;
"""+lab[lab.index("static int future"):lab.index("  for(int m:{8,16,28}")]+inc("audit_fold")+lab[lab.index("  ++frames;"):]
add('int main(){',fixed)
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' double maxRowS=0;',s.index('int main(int argc'))]+' return measureMotion(argv+1);\n}\n'

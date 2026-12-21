from lark import *
def vectorize(z,opt=1):
 lines='#if defined(__GNUC__) && defined(__x86_64__) && !defined(__clang__)\n'
 if opt&1:lines+='#pragma GCC target("avx2,popcnt,bmi,bmi2,lzcnt")\n'
 if opt&2:lines+='#pragma GCC optimize("unroll-loops")\n'
 z=z.replace('using namespace std;',lines+'#endif\nusing namespace std;')
 return z
def tern(opt):
 z=signal(swift(rook())).replace('  strength=.78;','  strength=-.23;').replace('echo.start(5)','echo.start(17)')
 return vectorize(z,opt) if opt else z
if __name__=='__main__':
 ship('crossbill',tern(int(sys.argv[1]) if len(sys.argv)>1 else 1),350)
